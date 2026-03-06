#ifndef SEARCHBYTEXTSTRATEGY_H
#define SEARCHBYTEXTSTRATEGY_H

#pragma once
#include "ISearchStrategy.h"

class SearchByTextStrategy : public ISearchStrategy {
public:
    std::vector<Entry> search(const std::vector<Entry>& entries,
                              const QString& param) override {
        std::vector<Entry> result;
        for (const auto& e : entries)
            if (e.getText().contains(param, Qt::CaseInsensitive))
                result.push_back(e);
        return result;
    }
};

#endif // SEARCHBYTEXTSTRATEGY_H
