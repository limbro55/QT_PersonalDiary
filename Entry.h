#ifndef ENTRY_H
#define ENTRY_H

#pragma once
#include <QString>
#include <QDate>

class Entry {
private:
    int id;
    int userId;
    QDate date;
    QString mood;
    QString text;

public:
    Entry(int id, int userId, const QDate& date, const QString& mood, const QString& text)
        : id(id), userId(userId), date(date), mood(mood), text(text) {}
    int getId() const { return id; }
    int getUserId() const { return userId; }
    QDate getDate() const { return date; }
    QString getMood() const { return mood; }
    QString getText() const { return text; }

    QString getShortPreview() const{
        return text.left(30) + (text.length() > 30 ? "...": "");
    }
    bool containsText(const QString& keyword) const{
        return text.contains(keyword, Qt:: CaseInsensitive);
    }
};

#endif // ENTRY_H
