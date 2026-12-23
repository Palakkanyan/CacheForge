#ifndef CACHE_H
#define CACHE_H

#include <string>
#include <optional>
#include <cstddef>

struct Stats {
    size_t hits = 0;
    size_t misses = 0;
    size_t evictions = 0;
};

class Cache {
public:
    virtual ~Cache() = default;

    virtual void put(const std::string& key,
                     const std::string& value) = 0;

    virtual std::optional<std::string> get(
        const std::string& key) = 0;

    virtual size_t size() const = 0;

    virtual void clear() = 0;

    virtual Stats getStats() const = 0;
};

#endif