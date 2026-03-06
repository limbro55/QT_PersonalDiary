#ifndef USER_H
#define USER_H

#pragma once
#include <QString>

class User {
private:
    int id;
    QString username;
    QString password;

public:
    User(int id, const QString& username, const QString& password)
        : id(id), username(username), password(password) {}

    int getId() const { return id; }
    QString getUsername() const { return username; }
    QString getPassword() const { return password; }
};

#endif // USER_H
