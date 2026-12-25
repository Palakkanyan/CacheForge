#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "cache.h"
#include <string>
#include <optional>
#include <utility>
#include <unordered_map>
#include <list>
#include <cstddef>

class LRUCache : public Cache {
private:
    size_t capacity_;

    std::list<std::pair<std::string, std::string>> cacheList;

    std::unordered_map<
        std::string,
        std::list<std::pair<std::string, std::string>>::iterator
    > cacheMap;
    Stats stats{};

public:
    explicit LRUCache(size_t capacity);

    void put(const std::string& key,
             const std::string& value) override;

    std::optional<std::string> get(
        const std::string& key) override;

    size_t size() const override;

    // Removes all entries; statistics are preserved.
    void clear() override;

    Stats getStats() const override;
};

#endif