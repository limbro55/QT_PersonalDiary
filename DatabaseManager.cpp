#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>
#include <QDate>

DatabaseManager::DatabaseManager() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("diary.db");
    db.open();

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "username TEXT UNIQUE,"
               "password TEXT)");

    query.exec("CREATE TABLE IF NOT EXISTS entries ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "user_id INTEGER,"
               "date TEXT,"
               "mood TEXT,"
               "text TEXT)");
}

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

void DatabaseManager::addObserver(IObserver* obs) {
    observers.push_back(obs);
}

void DatabaseManager::notifyObservers() {
    for (auto obs : observers)
        obs->update();
}

bool DatabaseManager::registerUser(const QString& username, const QString& password) {
    QString hashedPassword = hashPassword(password);

    QSqlQuery query;
    query.prepare("INSERT INTO users (username, password) VALUES (?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);
    return query.exec();
}

bool DatabaseManager::login(const QString& username, const QString& password, int& userId) {
    QString hashedPassword = hashPassword(password);

    QSqlQuery query;
    query.prepare("SELECT id FROM users WHERE username=? AND password=?");
    query.addBindValue(username);
    query.addBindValue(password);
    if (query.exec() && query.next()) {
        userId = query.value(0).toInt();
        return true;
    }
    return false;
}

void DatabaseManager::addEntry(const Entry& entry) {
    QSqlQuery query;
    query.prepare("INSERT INTO entries (user_id, date, mood, text) VALUES (?, ?, ?, ?)");
    query.addBindValue(entry.getUserId());
    query.addBindValue(entry.getDate().toString("yyyy-MM-dd"));
    query.addBindValue(entry.getMood());
    query.addBindValue(entry.getText());
    query.exec();
    notifyObservers();
}

void DatabaseManager::deleteEntry(int entryId) {
    QSqlQuery query;
    query.prepare("DELETE FROM entries WHERE id=?");
    query.addBindValue(entryId);
    query.exec();
    notifyObservers();
}

std::vector<Entry> DatabaseManager::getEntries(int userId) {
    std::vector<Entry> result;
    QSqlQuery query;
    query.prepare("SELECT * FROM entries WHERE user_id=?");
    query.addBindValue(userId);
    query.exec();

    while (query.next()) {
        result.emplace_back(
            query.value("id").toInt(),
            userId,
            QDate::fromString(query.value("date").toString(), "yyyy-MM-dd"),
            query.value("mood").toString(),
            query.value("text").toString()
            );
    }
    return result;
}

void DatabaseManager::updateEntry(const Entry& entry)
{
    QSqlQuery query;
    query.prepare("UPDATE entries SET date=?, mood=?, text=? WHERE id=?");

    query.addBindValue(entry.getDate().toString("yyyy-MM-dd"));
    query.addBindValue(entry.getMood());
    query.addBindValue(entry.getText());
    query.addBindValue(entry.getId());

    query.exec();
    notifyObservers();
}

std::vector<QString> DatabaseManager::getMostUsedMoods(int userId){
    QSqlQuery query;
    query.prepare("SELECT mood, COUNT(mood) as cnt FROM entries"
                  "WHERE user_id = ? GROUP BY mood ORDER BY cnt DESC");
    query.addBindValue(userId);
    query.exec();

    std::vector<QString> moods;
    while(query.next()){
        moods.push_back(query.value(0).toString());
    }

    QStringList defaults = {"Happy", "Neutral", "Anxious", "Excited", "Sad"};
    for(const auto& m : defaults){
        if(std::find(moods.begin(), moods.end(), m) == moods.end()){
            moods.push_back(m);
        }
    }
    return moods;
}
