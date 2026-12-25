#include <gtest/gtest.h>
#include "lru_cache.h"

// Test 1: Basic put, get and eviction
TEST(LRUCacheTest, BasicPutGetAndEviction) {
    LRUCache cache(3);

    cache.put("1", "100");
    cache.put("2", "200");
    cache.put("3", "300");

    EXPECT_EQ(cache.size(), 3);

    auto result = cache.get("1");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, "100");

    cache.put("4", "400");

    auto missing = cache.get("2");
    EXPECT_FALSE(missing.has_value());

    auto value3 = cache.get("3");
    ASSERT_TRUE(value3.has_value());
    EXPECT_EQ(*value3, "300");

    auto value4 = cache.get("4");
    ASSERT_TRUE(value4.has_value());
    EXPECT_EQ(*value4, "400");
}

// Test 2: Updating an existing key
TEST(LRUCacheTest, UpdatesExistingKey) {
    LRUCache cache(3);

    cache.put("3", "300");
    cache.put("3", "updated");

    auto result = cache.get("3");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, "updated");
}

// Test 3: Clear operation
TEST(LRUCacheTest, ClearsCache) {
    LRUCache cache(2);

    cache.put("A", "1");
    cache.clear();

    EXPECT_EQ(cache.size(), 0);
}

// Test 4: Capacity zero
TEST(LRUCacheTest, HandlesZeroCapacity) {
    LRUCache cache(0);

    cache.put("1", "100");

    EXPECT_EQ(cache.size(), 0);

    auto result = cache.get("1");
    EXPECT_FALSE(result.has_value());
}

// Test 5: LRU eviction order
TEST(LRUCacheTest, EvictsLeastRecentlyUsedKey) {
    LRUCache cache(2);

    cache.put("A", "1");
    cache.put("B", "2");

    auto valueA = cache.get("A");
    ASSERT_TRUE(valueA.has_value());

    cache.put("C", "3");

    auto valueB = cache.get("B");
    EXPECT_FALSE(valueB.has_value());

    auto resultA = cache.get("A");
    ASSERT_TRUE(resultA.has_value());
    EXPECT_EQ(*resultA, "1");

    auto resultC = cache.get("C");
    ASSERT_TRUE(resultC.has_value());
    EXPECT_EQ(*resultC, "3");
}

// Test 6: Cache statistics
TEST(LRUCacheTest, TracksCacheStatistics) {
    LRUCache cache(2);

    cache.put("A", "1");
    cache.put("B", "2");

    auto a = cache.get("A");
    auto b = cache.get("B");
    auto c = cache.get("A");
    auto d = cache.get("C");

    Stats s = cache.getStats();

    EXPECT_EQ(s.hits, 3);
    EXPECT_EQ(s.misses, 1);
    EXPECT_EQ(s.evictions, 0);
}

// Test 7: Update recency
TEST(LRUCacheTest, UpdatingKeyMakesItRecentlyUsed) {
    LRUCache cache(2);

    cache.put("A", "1");
    cache.put("B", "2");

    cache.put("A", "updated");

    EXPECT_EQ(cache.size(), 2);
    EXPECT_EQ(cache.getStats().evictions, 0);

    cache.put("C", "3");

    auto b = cache.get("B");
    EXPECT_FALSE(b.has_value());

    auto a = cache.get("A");
    ASSERT_TRUE(a.has_value());
    EXPECT_EQ(*a, "updated");

    auto c = cache.get("C");
    ASSERT_TRUE(c.has_value());
    EXPECT_EQ(*c, "3");

    EXPECT_EQ(cache.getStats().evictions, 1);
}

// Test 8: Capacity one
TEST(LRUCacheTest, HandlesCapacityOne) {
    LRUCache cache(1);

    cache.put("A", "1");
    cache.put("B", "2");

    EXPECT_EQ(cache.size(), 1);

    auto a = cache.get("A");
    EXPECT_FALSE(a.has_value());

    auto b = cache.get("B");
    ASSERT_TRUE(b.has_value());
    EXPECT_EQ(*b, "2");
}

// Test 9: Clear removes entries but preserves statistics
TEST(LRUCacheTest, ClearPreservesStatistics) {
    LRUCache cache(2);

    cache.put("A", "1");

    auto hit = cache.get("A");
    ASSERT_TRUE(hit.has_value());
    EXPECT_EQ(*hit, "1");

    auto miss = cache.get("Z");
    EXPECT_FALSE(miss.has_value());

    Stats beforeClear = cache.getStats();

    cache.clear();

    EXPECT_EQ(cache.size(), 0);

    Stats afterClear = cache.getStats();

    EXPECT_EQ(afterClear.hits, beforeClear.hits);
    EXPECT_EQ(afterClear.misses, beforeClear.misses);
    EXPECT_EQ(afterClear.evictions, beforeClear.evictions);

    auto oldResult = cache.get("A");
    EXPECT_FALSE(oldResult.has_value());

    cache.put("B", "2");

    auto newResult = cache.get("B");
    ASSERT_TRUE(newResult.has_value());
    EXPECT_EQ(*newResult, "2");

    EXPECT_EQ(cache.size(), 1);
}
