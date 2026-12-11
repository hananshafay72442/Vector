#pragma once

#include <QObject>
#include <QString>
#include <QUuid>

#include "../../application/AuthenticationService.h"

namespace satellite::authentication
{
class AuthViewModel final : public QObject
{
    Q_OBJECT
    
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString currentUserName READ currentUserName NOTIFY currentUserChanged)
    Q_PROPERTY(QString currentUserEmail READ currentUserEmail NOTIFY currentUserChanged)
    Q_PROPERTY(bool authenticated READ isAuthenticated NOTIFY authenticatedChanged)
public:
    explicit AuthViewModel(
        AuthenticationService& authenticationService,
        QObject *parent = nullptr
    );

    QString errorMessage() const;
    QString currentUserName() const;
    QString currentUserEmail() const;
    bool isAuthenticated() const noexcept;
    void restoreSession();

    Q_INVOKABLE bool registerUser(
        const QString& name,
        const QString& email,
        const QString& password
    );

    Q_INVOKABLE bool login(
        const QString &email,
        const QString &password,
        bool keepSignedIn
    );

    Q_INVOKABLE void logout();

signals:
    void errorMessageChanged();
    void currentUserChanged();
    void authenticatedChanged();

    void registrationSucceeded();
    void authenticationSucceeded();
    void loggedOut();

private:
    void setErrorMessage(QString message);
    void completeLogin(const User &user);

    QString messageForStatus(AuthenticationStatus status) const;

    AuthenticationService& m_authenticationService;

    QUuid m_currentUserId;
    QString m_currentUserName;
    QString m_currentUserEmail;
    QString m_errorMessage;

    bool m_authenticated = false;
};
}