#ifndef ISEARCHSTRATEGY_H
#define ISEARCHSTRATEGY_H

#include <vector>
#include "Entry.h"

class ISearchStrategy {
public:
    virtual ~ISearchStrategy() = default;
    virtual std::vector<Entry> search(const std::vector<Entry>& entries,
                                      const QString& param) = 0;
};

class SearchByTextStrategy : public ISearchStrategy {
public:
    std::vector<Entry> search(const std::vector<Entry>& entries, const QString& criteria) override {
        if (criteria.isEmpty()) return entries;
        std::vector<Entry> result;
        for (const auto& e : entries) {
            if (e.containsText(criteria)) result.push_back(e);
        }
        return result;
    }
};

class SearchByMoodStrategy : public ISearchStrategy{
public:
    std::vector<Entry> search(const std::vector<Entry>& entries, const QString& criteria) override{
        if(criteria == "All Moods" || criteria.isEmpty()) return entries;
        std::vector<Entry> result;
        for(const auto& e : entries){
            if(e.getMood() == criteria) result.push_back(e);
        }
        return result;
    }
};

class SearchByDateStrategy : public ISearchStrategy{
public:
    std::vector<Entry> search(const std::vector<Entry>& entries, const QString& criteria) override {
        std::vector<Entry> result;
        for(const auto& e : entries){
            if(e.getDate().toString("yyyy.MM.dd") == criteria){
                result.push_back(e);
            }
        }
        return result;
    }

};

#endif // ISEARCHSTRATEGY_H
