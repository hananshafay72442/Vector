#pragma once

#include <QString>
#include <QUuid>

namespace satellite::authentication
{

class User
{
public:
    User(QUuid id, QString name, QString email, QString passwordHash);

    const QUuid& id() const noexcept;
    const QString& name() const noexcept;
    const QString& email() const noexcept;
    const QString& passwordHash() const noexcept;

private:
    QUuid m_id;
    QString m_name;
    QString m_email;
    QString m_passwordHash;
};

}