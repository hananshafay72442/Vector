#include "WindowsRememberedSessionStore.h"

#ifdef Q_OS_WIN
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <windows.h>
#include <wincred.h>
#endif

namespace satellite::authentication
{
#ifdef Q_OS_WIN
namespace
{
constexpr wchar_t credentialName[] = L"Vector/SatelliteManagement/RememberedSession";
}

bool WindowsRememberedSessionStore::save(const RememberedSession &session)
{
    const QJsonObject record{
        {"userId", session.userId.toString(QUuid::WithoutBraces)},
        {"expiresAt", session.expiresAt.toUTC().toString(Qt::ISODate)}
    };
    QByteArray payload = QJsonDocument(record).toJson(QJsonDocument::Compact);

    CREDENTIALW credential{};
    credential.Type = CRED_TYPE_GENERIC;
    credential.TargetName = const_cast<wchar_t *>(credentialName);
    credential.CredentialBlob = reinterpret_cast<LPBYTE>(payload.data());
    credential.CredentialBlobSize = static_cast<DWORD>(payload.size());
    credential.Persist = CRED_PERSIST_LOCAL_MACHINE;

    return CredWriteW(&credential, 0) != FALSE;
}

std::optional<RememberedSession> WindowsRememberedSessionStore::load() const
{
    PCREDENTIALW credential = nullptr;
    if (!CredReadW(credentialName, CRED_TYPE_GENERIC, 0, &credential))
        return std::nullopt;

    const QByteArray payload(
        reinterpret_cast<const char *>(credential->CredentialBlob),
        credential->CredentialBlobSize
    );
    CredFree(credential);

    const QJsonObject record = QJsonDocument::fromJson(payload).object();
    const RememberedSession session{
        QUuid::fromString(record.value("userId").toString()),
        QDateTime::fromString(record.value("expiresAt").toString(), Qt::ISODate)
    };

    if (session.userId.isNull() || !session.expiresAt.isValid())
        return std::nullopt;

    return session;
}

bool WindowsRememberedSessionStore::clear()
{
    if (CredDeleteW(credentialName, CRED_TYPE_GENERIC, 0))
        return true;

    return GetLastError() == ERROR_NOT_FOUND;
}

#else

bool WindowsRememberedSessionStore::save(const RememberedSession &)
{
    return false;
}

std::optional<RememberedSession> WindowsRememberedSessionStore::load() const
{
    return std::nullopt;
}

bool WindowsRememberedSessionStore::clear()
{
    return true;
}
#endif
}