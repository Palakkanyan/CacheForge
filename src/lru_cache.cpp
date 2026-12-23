#include "lru_cache.h"

LRUCache::LRUCache(size_t capacity) : capacity_(capacity) {}
void LRUCache::put(const std::string& key,
                   const std::string& value) {

    if (capacity_ == 0) {
        return;
    }

    auto it = cacheMap.find(key);

    if (it != cacheMap.end()) {
        it->second->second = value;
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        return;
    }

    if (cacheList.size() == capacity_) {
        std::string oldKey = cacheList.back().first;

        cacheMap.erase(oldKey);
        cacheList.pop_back();

        stats.evictions++;
    }

    cacheList.push_front({key, value});
    cacheMap[key] = cacheList.begin();
}

std::optional<std::string> LRUCache::get(
    const std::string& key) {

    auto it = cacheMap.find(key);

    if (it == cacheMap.end()) {
        stats.misses++;
        return std::nullopt;
    }

    stats.hits++;

    cacheList.splice(cacheList.begin(), cacheList, it->second);

    return it->second->second;
}

size_t LRUCache::size() const {
    return cacheList.size();
}

void LRUCache::clear() {
    cacheList.clear();
    cacheMap.clear();

    stats = Stats{};
}

Stats LRUCache::getStats() const {
    return stats;
}