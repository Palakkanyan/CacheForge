#include "lru_cache.h"
#include <cassert>
#include <iostream>

int main() {
    LRUCache cache(3);

    cache.put("1", "100");
    cache.put("2", "200");
    cache.put("3", "300");

    assert(cache.size() == 3);

    assert(cache.get("1") == "100");

    cache.put("4", "400");

    assert(!cache.get("2").has_value());
    assert(cache.get("3") == "300");
    assert(cache.get("4") == "400");

    // Test 1: Updating an existing key
    cache.put("3", "updated");
    assert(cache.get("3") == "updated");

    // Test 2: Clear operation
    cache.clear();
    assert(cache.size() == 0);

    // Test 3: Capacity zero
    LRUCache emptyCache(0);
    emptyCache.put("1", "100");
    assert(emptyCache.size() == 0);
    assert(!emptyCache.get("1").has_value());

    // Test 4: LRU eviction order
    LRUCache orderCache(2);

    orderCache.put("A", "1");
    orderCache.put("B", "2");

    orderCache.get("A");  // A becomes recently used

    orderCache.put("C", "3"); // B should be evicted

    assert(orderCache.get("B") == std::nullopt);
    assert(orderCache.get("A") == "1");
    assert(orderCache.get("C") == "3");

    // Test 5: Cache statistics
    Stats s = orderCache.getStats();

    assert(s.hits == 3);
    assert(s.misses == 1);
    assert(s.evictions == 1);

    // Test 6: Update recency
    LRUCache updateCache(2);

    updateCache.put("A", "1");
    updateCache.put("B", "2");

    updateCache.put("A", "updated");

    assert(updateCache.size() == 2);
    assert(updateCache.getStats().evictions == 0);

    updateCache.put("C", "3");

    assert(!updateCache.get("B").has_value());
    assert(updateCache.get("A") == "updated");
    assert(updateCache.get("C") == "3");

    assert(updateCache.getStats().evictions == 1);

    // Test 7: Capacity one
    LRUCache singleCache(1);

    singleCache.put("A", "1");
    singleCache.put("B", "2");

    assert(singleCache.size() == 1);
    assert(!singleCache.get("A").has_value());
    assert(singleCache.get("B") == "2");

    //Test 8: Clear resets cache and statistics
    LRUCache clearCache(2);

    clearCache.put("A", "1");
    clearCache.get("A");

    clearCache.clear();

    assert(clearCache.size() == 0);
    assert(clearCache.getStats().hits == 0);
    assert(clearCache.getStats().misses == 0);
    assert(clearCache.getStats().evictions == 0);

    clearCache.put("B", "2");

    assert(clearCache.get("B") == "2");
    assert(clearCache.size() == 1);

    std::cout << "All tests passed!\n";

    return 0;
}