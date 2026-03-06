#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <vector>
#include "IObserver.h"
#include "Entry.h"
#include <QCryptographicHash>

class DatabaseManager {
private:
    QSqlDatabase db;
    std::vector<IObserver*> observers;

    DatabaseManager();
public:
    static DatabaseManager& instance();

    static QString hashPassword(const QString& password) {
        QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
        return QString(hash.toHex());
    }

    void addObserver(IObserver* obs);
    void notifyObservers();

    bool login(const QString& username, const QString& password, int& userId);
    bool registerUser(const QString& username, const QString& password);

    void addEntry(const Entry& entry);
    void deleteEntry(int entryId);
    void updateEntry(const Entry& entry);
    std::vector<Entry> getEntries(int userId);
    std::vector<QString> getMostUsedMoods(int userId);
};

#endif // DATABASEMANAGER_H
