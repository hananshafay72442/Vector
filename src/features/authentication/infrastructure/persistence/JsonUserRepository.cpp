#include "JsonUserRepository.h"

#include "../../domain/UserEmailTree.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QList>
#include <QLockFile>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace satellite::authentication
{
namespace
{
struct UsersFileState
{
    bool exists;
    qint64 size;
    QDateTime lastModified;
    QDateTime metadataChanged;

    bool operator==(const UsersFileState &) const = default;
};

UsersFileState usersFileState(const QString &path)
{
    const QFileInfo file(path);
    return {file.exists(), file.size(), file.lastModified(), file.metadataChangeTime()};
}

// File handling
QJsonArray readUsers(const QString& filePath)
{
    QFile file(filePath);

    if (!file.exists())
        return {};

    if (!file.open(QIODevice::ReadOnly))
    {
        throw std::runtime_error(
            "Could not open users file: " +
            file.errorString().toStdString()
        );
    }

    QJsonParseError error;

    const QJsonDocument document =
        QJsonDocument::fromJson(file.readAll(), &error);

    if (error.error != QJsonParseError::NoError)
    {
        throw std::runtime_error(
            "Invalid users JSON syntax: " +
            error.errorString().toStdString()
        );
    }

    if (!document.isArray())
    {
        throw std::runtime_error(
            "Invalid users JSON structure: expected an array."
        );
    }

    return document.array();
}

QJsonObject userToJson(const User& user)
{
    return {
        {"id", user.id().toString()},
        {"name", user.name()},
        {"email", user.email()},
        {"passwordHash", user.passwordHash()}
    };
}

User userFromJson(const QJsonObject& object)
{
    const QString idString = object.value("id").toString();
    const QString name = object.value("name").toString();
    const QString email = object.value("email").toString();
    const QString passwordHash = object.value("passwordHash").toString();

    const QUuid id = QUuid::fromString(idString);

    if (id.isNull() ||
        name.trimmed().isEmpty() ||
        email.trimmed().isEmpty() ||
        passwordHash.isEmpty() ||
        !object.value("id").isString() ||
        !object.value("name").isString() ||
        !object.value("email").isString() ||
        !object.value("passwordHash").isString())
    {
        throw std::runtime_error("Invalid user record in JSON file.");
    }

    return User(id, name, email, passwordHash);
}

bool writeUsers(const QString& filePath, const QJsonArray& users)
{
    QSaveFile file(filePath);

    if (!file.open(QIODevice::WriteOnly))
        return false;

    const QByteArray json =
        QJsonDocument(users).toJson(QJsonDocument::Indented);

    if (file.write(json) != json.size())
    {
        file.cancelWriting();
        return false;
    }

    return file.commit();
}

void insertBalanced(UserEmailTree &tree, const QList<User> &users, qsizetype begin, qsizetype end)
{
    if (begin >= end)
        return;

    const qsizetype middle = begin + (end - begin) / 2;
    tree.insert(users.at(middle));
    insertBalanced(tree, users, begin, middle);
    insertBalanced(tree, users, middle + 1, end);
}
}

struct JsonUserRepository::EmailIndex
{
    UsersFileState fileState;
    QJsonArray users;
    UserEmailTree byEmail;
};

// IUserRepository Implementation
JsonUserRepository::JsonUserRepository(QString filePath)
    : m_filePath(std::move(filePath))
{
    if (m_filePath.isEmpty())
    {
        const QString appDataPath =
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
            );

        if (appDataPath.isEmpty())
            throw std::runtime_error("Application data directory unavailable.");

        m_filePath = QDir(appDataPath).filePath("users.json");
    }

    const QString directory =
        QFileInfo(m_filePath).absolutePath();

    if (!QDir().mkpath(directory))
        throw std::runtime_error("Could not create users storage directory.");
}

JsonUserRepository::~JsonUserRepository() = default;

void JsonUserRepository::refreshEmailIndex() const
{
    const UsersFileState currentState = usersFileState(m_filePath);
    if (m_emailIndex && m_emailIndex->fileState == currentState)
        return;

    auto index = std::make_unique<EmailIndex>();
    index->fileState = currentState;
    index->users = readUsers(m_filePath);

    const QJsonArray &users = index->users;
    QList<User> sortedUsers;
    sortedUsers.reserve(users.size());
    for (const QJsonValue &value : users)
    {
        if (!value.isObject())
            throw std::runtime_error("Invalid user record in JSON file.");

        sortedUsers.append(userFromJson(value.toObject()));
    }

    const auto emailKey = [](const User &user) {
        return UserEmailTree::keyForEmail(user.email());
    };

    // Keep the first record if a legacy file contains duplicate emails.
    std::stable_sort(
        sortedUsers.begin(),
        sortedUsers.end(),
        [&emailKey](const User &left, const User &right) {
            return emailKey(left) < emailKey(right);
        }
    );
    sortedUsers.erase(
        std::unique(
            sortedUsers.begin(),
            sortedUsers.end(),
            [&emailKey](const User &left, const User &right) {
                return emailKey(left) == emailKey(right);
            }
        ),
        sortedUsers.end()
    );

    insertBalanced(index->byEmail, sortedUsers, 0, sortedUsers.size());
    m_emailIndex = std::move(index);
}

std::optional<User> JsonUserRepository::findByEmail(const QString &email) const
{
    const std::lock_guard indexLock(m_indexMutex);
    refreshEmailIndex();

    if (const User *user = m_emailIndex->byEmail.search(UserEmailTree::keyForEmail(email)))
        return *user;

    return std::nullopt;
}

std::optional<User> JsonUserRepository::findById(const QUuid &id) const
{
    const QJsonArray users = readUsers(m_filePath);

    for (const QJsonValue &value : users)
    {
        if (!value.isObject())
            throw std::runtime_error("Invalid user record in JSON file.");

        const User user = userFromJson(value.toObject());
        if (user.id() == id)
            return user;
    }

    return std::nullopt;
}

bool JsonUserRepository::add(const User& user)
{
    const std::lock_guard indexLock(m_indexMutex);
    QLockFile fileLock(m_filePath + QStringLiteral(".lock"));
    if (!fileLock.tryLock(0))
        return false;

    refreshEmailIndex();
    if (m_emailIndex->byEmail.search(UserEmailTree::keyForEmail(user.email())))
        return false;

    // Keep the staged change out of the cache until the file save succeeds.
    auto index = std::move(m_emailIndex);
    index->byEmail.insert(user);
    index->users.append(userToJson(user));
    if (!writeUsers(m_filePath, index->users))
        return false;

    index->fileState = usersFileState(m_filePath);
    m_emailIndex = std::move(index);
    return true;
}
}