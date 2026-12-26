#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include "cache.h"

#include <list>
#include <unordered_map>
#include <string>
#include <cstddef>
#include <optional>

class LFUCache : public Cache {

private:

    // Information associated with each key
    struct NodeInfo {
        std::string value;
        size_t freq;
        std::list<std::string>::iterator pos;
    };

    size_t capacity_;
    size_t minFreq = 0;

    // Key -> value, frequency and iterator
    std::unordered_map<std::string, NodeInfo> keyMap;

    // Frequency -> list of keys
    std::unordered_map<size_t, std::list<std::string>> freqMap;

    Stats stats{};

    // Helper function
    void updateFrequency(const std::string& key);

public:

    explicit LFUCache(size_t capacity);

    void put(const std::string& key,
             const std::string& value) override;

    std::optional<std::string> get(
        const std::string& key) override;

    size_t size() const override;

    void clear() override;

    Stats getStats() const override;
};

#endif