#ifndef ENTRYFACTORY_H
#define ENTRYFACTORY_H

#pragma once
#include "Entry.h"

class EntryFactory {
public:
    static Entry create(int userId,
                        const QDate& date,
                        const QString& mood,
                        const QString& text) {
        return Entry(-1, userId, date, mood, text);
    }
};

#endif // ENTRYFACTORY_H
