#include <gtest/gtest.h>
#include "lfu_cache.h"

// Test 1: Basic put, get and miss
TEST(LFUCacheTest, BasicPutGetAndMiss) {
    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    auto result = cache.get("A");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, "100");

    auto missing = cache.get("C");

    EXPECT_FALSE(missing.has_value());
}

// Test 2: Evicts least frequently used key
TEST(LFUCacheTest, EvictsLeastFrequentlyUsed) {
    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    auto valueA = cache.get("A");
    ASSERT_TRUE(valueA.has_value());

    cache.put("C", "300");

    // B should be evicted because its frequency is lower.
    auto resultB = cache.get("B");
    EXPECT_FALSE(resultB.has_value());

    // A and C should still exist.
    auto resultA = cache.get("A");
    ASSERT_TRUE(resultA.has_value());
    EXPECT_EQ(*resultA, "100");

    auto resultC = cache.get("C");
    ASSERT_TRUE(resultC.has_value());
    EXPECT_EQ(*resultC, "300");
}

// Test 3: LRU tie-breaking when frequencies are equal
TEST(LFUCacheTest, LruTieBreaking) {
    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    cache.get("A");
    cache.get("B");

    cache.put("C", "300");

    // A should be evicted because it is older.
    auto resultA = cache.get("A");
    EXPECT_FALSE(resultA.has_value());

    auto resultB = cache.get("B");
    ASSERT_TRUE(resultB.has_value());
    EXPECT_EQ(*resultB, "200");

    auto resultC = cache.get("C");
    ASSERT_TRUE(resultC.has_value());
    EXPECT_EQ(*resultC, "300");
}

// Test 4: Updating an existing key
TEST(LFUCacheTest, UpdatesExistingKey) {
    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    cache.put("A", "updated");

    EXPECT_EQ(cache.size(), 2u);

    cache.put("C", "300");

    // B should be evicted because its frequency is lower.
    auto resultB = cache.get("B");
    EXPECT_FALSE(resultB.has_value());

    // A should contain the updated value.
    auto resultA = cache.get("A");
    ASSERT_TRUE(resultA.has_value());
    EXPECT_EQ(*resultA, "updated");

    auto resultC = cache.get("C");
    ASSERT_TRUE(resultC.has_value());
    EXPECT_EQ(*resultC, "300");
}

// Test 5: Popular key survives a one-time scan
TEST(LFUCacheTest, PopularKeySurvivesScan) {

    LFUCache cache(3);

    cache.put("A", "100");
    cache.put("B", "200");
    cache.put("C", "300");

    // Make A highly frequent.
    cache.get("A");
    cache.get("A");
    cache.get("A");
    cache.get("A");

    // Insert more new keys than the cache can accommodate.
    cache.put("D", "400");
    cache.put("E", "500");
    cache.put("F", "600");

    // LFU should protect popular key A.
    EXPECT_TRUE(cache.get("A").has_value());

    // The scan keys should have replaced the less frequent keys.
    EXPECT_TRUE(cache.get("F").has_value());
}

// Test 6: Handles capacity zero and one
TEST(LFUCacheTest, HandlesCapacityZeroAndOne) {

    // Capacity zero
    LFUCache cacheZero(0);

    cacheZero.put("A", "100");

    EXPECT_EQ(cacheZero.size(), 0u);

    auto resultZero = cacheZero.get("A");
    EXPECT_FALSE(resultZero.has_value());


    // Capacity one
    LFUCache cacheOne(1);

    cacheOne.put("A", "100");
    cacheOne.put("B", "200");

    EXPECT_EQ(cacheOne.size(), 1u);

    auto resultA = cacheOne.get("A");
    EXPECT_FALSE(resultA.has_value());

    auto resultB = cacheOne.get("B");
    ASSERT_TRUE(resultB.has_value());
    EXPECT_EQ(*resultB, "200");
}

// Test 7: Statistics and clear operation
TEST(LFUCacheTest, StatsAndClear) {
    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    // One hit
    auto hit = cache.get("A");
    ASSERT_TRUE(hit.has_value());

    // One miss
    auto miss = cache.get("C");
    EXPECT_FALSE(miss.has_value());

    // One eviction: B has lower frequency than A.
    cache.put("C", "300");

    Stats beforeClear = cache.getStats();

    EXPECT_EQ(beforeClear.hits, 1u);
    EXPECT_EQ(beforeClear.misses, 1u);
    EXPECT_EQ(beforeClear.evictions, 1u);

    cache.clear();

    EXPECT_EQ(cache.size(), 0u);

    Stats afterClear = cache.getStats();

    // Statistics should be preserved after clear.
    EXPECT_EQ(afterClear.hits, beforeClear.hits);
    EXPECT_EQ(afterClear.misses, beforeClear.misses);
    EXPECT_EQ(afterClear.evictions, beforeClear.evictions);
}
// Test 8: Frequency promotion and LFU vs LRU behaviour
TEST(LFUCacheTest, FrequencyPromotion) {

    LFUCache cache(3);

    cache.put("A", "100");
    cache.put("B", "200");
    cache.put("C", "300");

    // Make A highly frequent.
    cache.get("A");
    cache.get("A");
    cache.get("A");

    // Make B and C recently used.
    cache.get("B");
    cache.get("C");

    // Insert D.
    cache.put("D", "400");

    // A has the lowest recency but highest frequency.
    // B and C have freq 2, B is older, so B is evicted.
    // A has frequency 4, so LFU must preserve A.
    EXPECT_TRUE(cache.get("A").has_value());
    EXPECT_FALSE(cache.get("B").has_value());
    EXPECT_TRUE(cache.get("C").has_value());
    EXPECT_TRUE(cache.get("D").has_value());
}
// Test 9: Updates minimum frequency after eviction
TEST(LFUCacheTest, UpdatesMinFreqAfterEviction) {

    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    cache.get("A");  // A: freq 2, B: freq 1

    cache.put("C", "300"); // B evicted, C inserted with freq 1

    // Now A: freq 2, C: freq 1
    cache.put("D", "400"); // C should be evicted

    EXPECT_TRUE(cache.get("A").has_value());
    EXPECT_FALSE(cache.get("C").has_value());
    EXPECT_TRUE(cache.get("D").has_value());

    EXPECT_EQ(cache.size(), 2u);
}
// Test 10: Handles keys with different frequencies
TEST(LFUCacheTest, HandlesMixedFrequencies) {

    LFUCache cache(3);

    cache.put("A", "100");
    cache.put("B", "200");
    cache.put("C", "300");

    cache.get("A");
    cache.get("A");  // A: freq 3

    cache.get("B");  // B: freq 2

    cache.get("C");  // C: freq 2, most recently used

    // Frequencies: A = 3, B = 2, C = 2
    cache.put("D", "400");

    // LFU evicts B: lower frequency than A,
    // and older than C within the frequency-2 bucket.
    EXPECT_TRUE(cache.get("A").has_value());
    EXPECT_FALSE(cache.get("B").has_value());
    EXPECT_TRUE(cache.get("C").has_value());
    EXPECT_TRUE(cache.get("D").has_value());

    EXPECT_EQ(cache.size(), 3u);
}
// Test 11: Updating an existing key in a full cache should not cause eviction
TEST(LFUCacheTest, UpdatesExistingKeyWithoutEviction) {

    LFUCache cache(2);

    cache.put("A", "100");
    cache.put("B", "200");

    cache.put("A", "updated");

    EXPECT_EQ(cache.size(), 2u);
    EXPECT_EQ(cache.get("A").value(), "updated");

    EXPECT_TRUE(cache.get("B").has_value());

    EXPECT_EQ(cache.getStats().evictions, 0u);
}
// Test 12: Cache can be reused after clear
TEST(LFUCacheTest, ReusesCacheAfterClear) {

    LFUCache cache(3);

    cache.put("A", "100");
    cache.put("B", "200");
    cache.put("C", "300");

    // Create multiple frequency buckets.
    cache.get("A");  // A: freq 2
    cache.get("A");  // A: freq 3
    cache.get("B");  // B: freq 2

    cache.clear();

    EXPECT_EQ(cache.size(), 0u);

    // Reuse cache after clearing.
    cache.put("X", "400");
    cache.put("Y", "500");
    cache.put("Z", "600");

    EXPECT_EQ(cache.size(), 3u);

    // New entries should start with frequency 1.
    cache.get("X");  // X: freq 2

    // Z and Y both have frequency 1.
    // Y is older, so it should be evicted.
    cache.put("W", "700");

    EXPECT_TRUE(cache.get("X").has_value());
    EXPECT_FALSE(cache.get("Y").has_value());
    EXPECT_TRUE(cache.get("Z").has_value());
    EXPECT_TRUE(cache.get("W").has_value());

    EXPECT_EQ(cache.size(), 3u);
}
