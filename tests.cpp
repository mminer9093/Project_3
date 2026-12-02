// tests.cpp -- your own tests for HashMap and TreeMap.
//
// Name: Makoa Miner
// SDSU ID: 133675773
//
// Build and run with sanitizers:   make test
//
// Write tests for every public function, including edge cases. A few
// examples are provided to show the style. You will be asked about your
// tests in your code defense (for example, "which test would catch a
// missing rotation?").

#include <iostream>
#include <string>

#include "HashMap.h"
#include "TreeMap.h"
#include <vector>
#include <cmath>

// ---- Minimal test harness (no external libraries needed) ----
static int g_checks = 0;
static int g_failures = 0;

#define CHECK(expr)                                                     \
    do {                                                                \
        ++g_checks;                                                     \
        if (!(expr)) {                                                  \
            ++g_failures;                                               \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__         \
                      << "  " #expr "\n";                               \
        }                                                               \
    } while (0)

// ---- HashMap tests ----

static void testHashMapEmpty() {
    HashMap<int> m;
    CHECK(m.empty());
    CHECK(m.size() == 0);
    CHECK(!m.contains("anything"));
    CHECK(!m.get("anything").has_value());
}

static void testHashMapPutGet() {
    HashMap<int> m;
    CHECK(m.put("apple", 1));
    CHECK(m.get("apple") == 1);
    CHECK(!m.put("apple", 2));   // replace, not insert
    CHECK(m.get("apple") == 2);
    CHECK(m.size() == 1);
}

// TODO: more HashMap tests (remove, resizing, collisions, many keys, ...)

static void testHashMapRemove() {
    HashMap<int> m;

    m.put("apple", 1);
    m.put("banana", 2);
    m.put("cherry", 3);

    CHECK(m.size() == 3);

    CHECK(m.remove("banana"));
    CHECK(!m.contains("banana"));
    CHECK(!m.get("banana").has_value());        // checks if banana has value after being removed, false = pass
    CHECK(m.size() == 2);       // checks if removal changes size

    CHECK(m.contains("apple"));     // checks removal of banana did not effect rest of list
    CHECK(m.contains("cherry"));

    CHECK(!m.remove("banana"));     // tries to remove banana again, false = pass
    CHECK(m.size() == 2);
}

static void testHashMapRehash() {
    HashMap<int> m(2);      // creates a small hash map of 2 buckets to force rehashing

    std::size_t originalBucketCount = m.bucketCount();

    for (int i = 0; i < 10; ++i) {
        CHECK(m.put("key" + std::to_string(i), i));     // inserts unique keys and values
    }

    CHECK(m.bucketCount() > originalBucketCount);       // checks to make sure bucket count grew from 2
    CHECK(m.loadFactor() <= 2.0);       // checks assignment specified load factor
    CHECK(m.size() == 10);      // checks that all values are still stored after rehashing

    for (int i = 0; i < 10; ++i) {
        std::string key = "key" + std::to_string(i);

        CHECK(m.contains(key));     // to check if the key is still in the map and has its assigned value
        CHECK(m.get(key) == i);
    }
}

static void testHashMapCollisions() {
    HashMap<int> m(8);      // prevents exceeding LF

    CHECK(m.put("a", 1));       // key chosen based on hash function from ASCII
    CHECK(m.put("i", 2));
    CHECK(m.put("q", 3));

    CHECK(m.bucketCount() == 8);        // checks counts adn size don't change with collisions
    CHECK(m.size() == 3);
    CHECK(m.longestChain() == 3);

    CHECK(m.get("a") == 1);     // checks keys and values
    CHECK(m.get("i") == 2);
    CHECK(m.get("q") == 3);

    CHECK(m.remove("i"));       // check removal and its effect on count and size
    CHECK(m.size() == 2);
    CHECK(m.longestChain() == 2);

    CHECK(m.remove("q"));
    CHECK(m.size() == 1);
    CHECK(m.longestChain() == 1);

    CHECK(m.remove("a"));
    CHECK(m.empty());
    CHECK(m.longestChain() == 0);
}

static void testHashMapManyKeys() {
    HashMap<int> m;

    for (int i = 0; i < 100; ++i) {
        CHECK(m.put("item" + std::to_string(i), i));
    }

    CHECK(m.size() == 100);
    CHECK(m.loadFactor() <= 2.0);

    for (int i = 0; i < 100; ++i) {
        std::string key = "item" + std::to_string(i);       // checks that all keys and values are correct post rehash

        CHECK(m.contains(key));
        CHECK(m.get(key) == i);
    }

    for (int i = 0; i < 100; i += 2) {      // loops through only even values
        CHECK(m.remove("item" + std::to_string(i)));
    }

    CHECK(m.size() == 50);

    for (int i = 0; i < 100; ++i) {
        std::string key = "item" + std::to_string(i);

        if (i % 2 == 0) {
            CHECK(!m.contains(key));
        } else {
            CHECK(m.contains(key));
            CHECK(m.get(key) == i);
        }
    }
}

// END TODO ------------------------------------------------------------------------------------------------------------

// ---- TreeMap tests ----

static void testTreeMapEmpty() {
    TreeMap<int, int> t;
    CHECK(t.empty());
    CHECK(t.height() == -1);
    CHECK(!t.floorKey(5).has_value());
    CHECK(t.keys().empty());
}

// TODO: more TreeMap tests (ordering, floorKey cases, height bound, ...)
static void testTreeMapPutGet() {
    TreeMap<int, std::string> t;

    CHECK(t.put(20, "twenty"));
    CHECK(t.get(20) == "twenty");

    CHECK(!t.put(20, "updated"));       // false = pass, updates key 20 value does not make a new node
    CHECK(t.get(20) == "updated");

    CHECK(t.size() == 1);
    CHECK(!t.empty());
}

static void testTreeMapContains() {
    TreeMap<int, int> t;
    t.put(20, 200);
    t.put(10, 100);
    t.put(30, 300);

    CHECK(t.contains(20));
    CHECK(t.contains(10));
    CHECK(t.contains(30));

    CHECK(!t.contains(15));
    CHECK(!t.get(15).has_value());
}

static void testTreeMapKeys() {
    TreeMap<int, int> t;

    t.put(30, 300);
    t.put(10, 100);
    t.put(40, 400);
    t.put(20, 200);

    std::vector<int> expected{10, 20, 30, 40};      // to check the traversal is in order
    CHECK(t.keys() == expected);
}

static void testTreeMapFloorKey() {
    TreeMap<int, int> t;

    t.put(10, 100);
    t.put(20, 200);
    t.put(30, 300);
    t.put(40, 400);

    CHECK(t.floorKey(25) == 20);
    CHECK(t.floorKey(30) == 30);
    CHECK(!t.floorKey(5).has_value());      // make sure floorKey is only less than or equal to
    CHECK(t.floorKey(100) = 40);
}

static void testTreeMapHeight() {
    TreeMap<int, int> t;

    for (int i = 1; i <= 100; ++i) {
        t.put(i, i);
    }
    CHECK(t.size() == 100);
    CHECK(t.height() >= 0);

    double bound = 2.0 * std::log2(static_cast<double>(t.size() + 1));      // finds minimum allowed height
                                                                            // cast needed to keep decimal value
    CHECK(t.height() <= bound);
}

static void testTreeMapReplace() {
    TreeMap<int, int> t;
    t.put(20, 200);
    t.put(10, 100);
    t.put(30, 300);
    t.put(5, 50);
    t.put(15, 150);
    t.put(25, 250);
    t.put(35, 350);

    std::size_t oldSize = t.size();
    int oldHeight = t.height();
    std::vector<int> oldKeys = t.keys();

    CHECK(!t.put(20, 999));
    CHECK(t.height() == oldHeight);
    CHECK(t.keys() == oldKeys);
    CHECK(t.get(20) == 999);
}

// END TODO ------------------------------------------------------------------------------------------------------------

int main() {
    // hash map tests
    testHashMapEmpty();
    testHashMapPutGet();
    testHashMapRemove();
    testHashMapRehash();
    testHashMapCollisions();
    testHashMapManyKeys();

    // tree map tests
    testTreeMapEmpty();
    testTreeMapPutGet();
    testTreeMapContains();
    testTreeMapKeys();
    testTreeMapFloorKey();
    testTreeMapHeight();
    testTreeMapReplace();

    std::cout << (g_checks - g_failures) << " / " << g_checks
              << " checks passed\n";
    return g_failures == 0 ? 0 : 1;
}
