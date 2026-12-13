#pragma once

#include "../../../core/data_structures/BinarySearchTree.h"
#include "User.h"

namespace satellite::authentication
{
class UserEmailTree : public BinarySearchTree<User, QString>
{
public:
    static QString keyForEmail(const QString &email)
    {
        return email.trimmed().toLower();
    }

protected:
    QString getKey(const User &user) const override
    {
        return keyForEmail(user.email());
    }
};
}