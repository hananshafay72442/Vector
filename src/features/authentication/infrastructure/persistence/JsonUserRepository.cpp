#include "JsonUserRepository.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

#include <stdexcept>
#include <utility>

namespace satellite::authentication
{
namespace
{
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
}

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

std::optional<User> JsonUserRepository::findByEmail(
    const QString& email
) const
{
    const QString normalizedEmail =
        email.trimmed().toLower();

    const QJsonArray users = readUsers(m_filePath);

    for (const QJsonValue& value : users)
    {
        if (!value.isObject())
            throw std::runtime_error("Invalid user record in JSON file.");

        User user = userFromJson(value.toObject());

        if (user.email().compare(
                normalizedEmail,
                Qt::CaseInsensitive
            ) == 0)
        {
            return user;
        }
    }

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
    QJsonArray users = readUsers(m_filePath);

    users.append(userToJson(user));

    return writeUsers(m_filePath, users);
}
}