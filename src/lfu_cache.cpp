#include "lfu_cache.h"

LFUCache::LFUCache(size_t capacity)
    : capacity_(capacity), minFreq(0) {}

void LFUCache::updateFrequency(const std::string& key) {

    auto it = keyMap.find(key);

    size_t oldFreq = it->second.freq;

    auto oldIt = freqMap.find(oldFreq);

    auto& oldList = oldIt->second;

    oldList.erase(it->second.pos);

    if (oldList.empty()) {

        freqMap.erase(oldIt);

        if (minFreq == oldFreq) {
            minFreq = oldFreq + 1;
        }
    }

    size_t newFreq = oldFreq + 1;

    freqMap[newFreq].push_front(key);

    it->second.freq = newFreq;
    it->second.pos = freqMap[newFreq].begin();
}
std::optional<std::string> LFUCache::get(
    const std::string& key) {

    auto it = keyMap.find(key);

    if (it == keyMap.end()) {
        stats.misses++;
        return std::nullopt;
    }

    stats.hits++;

    updateFrequency(key);

    return it->second.value;
}
void LFUCache::put(const std::string& key,
                  const std::string& value) {

    if (capacity_ == 0) {
        return;
    }

    auto it = keyMap.find(key);

    // Case 1: Key already exists
    if (it != keyMap.end()) {
        it->second.value = value;
        updateFrequency(key);
        return;
    }

    // Case 2: Cache is full
    if (keyMap.size() == capacity_) {

        auto& minList = freqMap[minFreq];

        std::string oldKey = minList.back();

        minList.pop_back();

        keyMap.erase(oldKey);

        stats.evictions++;

        if (minList.empty()) {
            freqMap.erase(minFreq);
        }
    }

    // Case 3: Insert new key
    freqMap[1].push_front(key);

    keyMap.emplace(
        key,
        NodeInfo{value, 1, freqMap[1].begin()}
    );
    minFreq = 1;
}
size_t LFUCache::size() const {
    return keyMap.size();
}
void LFUCache::clear() {
    keyMap.clear();
    freqMap.clear();
    minFreq = 0;
}
Stats LFUCache::getStats() const {
    return stats;
}