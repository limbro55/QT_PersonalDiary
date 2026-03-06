#ifndef SEARCHMANAGER_H
#define SEARCHMANAGER_H

#pragma once
#include "ISearchStrategy.h"

class SearchManager {
private:
    ISearchStrategy* strategy;

public:
    void setStrategy(ISearchStrategy* strat) {
        strategy = strat;
    }

    std::vector<Entry> execute(const std::vector<Entry>& entries,
                               const QString& param) {
        if(!strategy) return entries;
        return strategy->search(entries, param);
    }
};

#endif // SEARCGMANAGER_H
