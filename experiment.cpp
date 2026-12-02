// experiment.cpp -- measurements for Part C.
//
// Name: Makoa Miner
// SDSU ID: 133675773
//
// Build:  make experiment
// Run:    ./experiment <your SDSU ID>
//
// The program writes four CSV files in the current directory. The headers
// are fixed so the instructor or ISA can re-run your program and compare
// results; do not change them. Fill in each TODO block.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Provided helpers: do not modify ----

// These helpers use only the raw output of std::mt19937_64, which the C++
// standard fixes exactly, so results are identical on every compiler and OS.
// (std::uniform_int_distribution and std::shuffle are NOT portable this way.)

// n distinct random lowercase keys of length 8-12, reproducible from seed.
static std::vector<std::string> makeKeys(std::uint64_t seed, std::size_t n) {
    std::mt19937_64 rng(seed);
    std::unordered_set<std::string> seen;
    std::vector<std::string> keys;
    keys.reserve(n);
    while (keys.size() < n) {
        std::string s(static_cast<std::size_t>(8 + rng() % 5), 'a');
        for (char& c : s) c = static_cast<char>('a' + rng() % 26);
        if (seen.insert(s).second) keys.push_back(s);
    }
    return keys;
}

// The integers 0..n-1 in a random order, reproducible from seed (Fisher-Yates).
[[maybe_unused]] static std::vector<int> shuffledInts(std::uint64_t seed, int n) {
    std::vector<int> v(static_cast<std::size_t>(n));
    std::iota(v.begin(), v.end(), 0);
    std::mt19937_64 rng(seed);
    for (std::size_t i = v.size(); i > 1; --i)
        std::swap(v[i - 1], v[rng() % i]);
    return v;
}

// A deliberately weak hash: the sum of the character codes.
[[maybe_unused]] static std::size_t weakHash(const std::string& s) {
    std::size_t h = 0;
    for (unsigned char c : s) h += c;
    return h;
}

// Seconds elapsed while running f().
template <class F>
static double timeIt(F f) {
    auto start = std::chrono::steady_clock::now();
    f();
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(stop - start).count();
}

// ---- Experiments ----

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <SDSU ID>\n";
        return 1;
    }
    const std::uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const std::size_t N = 200000;
    const std::vector<std::string> keys = makeKeys(seed, N);

    // E1: HashMap growth. Insert all N keys into one HashMap<int>, starting
    // from the default constructor. After every 1000th insert, write one row.
    {
        std::ofstream out("hash_growth.csv");
        out << "n,bucket_count,load_factor,longest_chain\n";
        // TODO

        HashMap<int> map;

        for (std::size_t i = 0; i < keys.size(); ++i) {
            map.put(keys[i], static_cast<int>(i));      // cast to change std::size_t to int for index->value

            if ((i + 1) % 1000 == 0) {
                out <<(i + 1) << "," << map.bucketCount() << "," << map.loadFactor() << ","
                << map.longestChain() << "\n";
            }
        }
        // END TODO ----------------------------------------------------------------------------------------------------
    }

    // E2: Hash quality. For both weakHash and HashMap<int>::hashString,
    // place all N keys into 65536 buckets (index = hash % 65536) WITHOUT
    // using the HashMap class, then count how many buckets have each chain
    // length. Write one row per (hash, chain_length) pair that occurs.
    {
        std::ofstream out("hash_quality.csv");
        out << "hash,chain_length,bucket_count\n";   // hash is "weak" or "mine"
        // TODO

        const std::size_t bucketCount = 65536;

        auto writeCSV = [&](const char* hashName, auto hashFunction) {      // allows selection of hash function
                                                                                  // with desired name
            std::vector<std::size_t> chains(bucketCount, 0);

            for (const std::string& key : keys) {
                std::size_t index = hashFunction(key) % bucketCount;
                chains[index]++;        // tracks keys in each bucket (saved as vector)
            }
            std::vector<std::size_t> frequency(keys.size() + 1, 0);

            for (std::size_t chainLength : chains) {        // loops through the chain length of each bucket
                frequency[chainLength]++;                   // gets buckets with each chain length
            }

            for (std::size_t chainLength = 0; chainLength < frequency.size(); ++chainLength) {
                if (frequency[chainLength] > 0) {       // checks if line should be printed based on for iteration
                    out << hashName << "," << chainLength << "," << frequency[chainLength] << "\n";
                }
            }
        };
        writeCSV("weak", weakHash);     // runs for each hash function
        writeCSV("mine", HashMap<int>::hashString);
        // END TODO ----------------------------------------------------------------------------------------------------
    }

    // E3: Tree height. For n = 2^10, 2^11, ..., 2^17, build a TreeMap<int,int>
    // from keys 0..n-1 inserted (a) in ascending order and (b) in the order
    // given by shuffledInts(seed, n).
    {
        std::ofstream out("tree_height.csv");
        out << "n,order,height,log2_n,bound_2log2_n_plus_1\n";  // order is "sorted" or "random"
        // TODO

        for (int exponent = 10; exponent <= 17; ++exponent) {
            int n = static_cast<int>(std::pow(2.0, exponent));      // calculates exponent

            double log2n = std::log2(static_cast<double>(n));

            double heightBound = 2.0 * log2n + 1.0;

            TreeMap<int, int> sortedTree;

            for (int i = 0; i < n; ++i) {
                sortedTree.put(i, i);
            }
            out << n << ",sorted," << sortedTree.height() << "," << log2n << "," << heightBound << "\n";

            TreeMap<int, int> randomTree;
            std::vector<int> order = shuffledInts(seed, n);

            for (int key : order) {
                randomTree.put(key, key);
            }

            out << n << ",random," << randomTree.height() << "," << log2n << "," << heightBound << "\n";
        }
        // END TODO ----------------------------------------------------------------------------------------------------
    }

    // E4: Timing. Using the N string keys, time (a) putting every key and
    // (b) getting every key, for HashMap<int> and TreeMap<std::string,int>.
    // Repeat each measurement 3 times and report the median.
    {
        std::ofstream out("timing.csv");
        out << "structure,operation,n,median_seconds\n";  // structure is "hash" or "tree"; operation is "put" or "get"
        // TODO

        auto median = [](std::vector<double> times) {       // allows correct median based on time
            std::sort(times.begin(), times.end());          // sort smallest to largest
            return times[1];                                        // [1] b/c 3 times indexed (0-2)
        };

        // HashMap put
        {
            std::vector<double> times;

            for (int trial = 0; trial < 3; ++trial) {
                HashMap<int> map;
                times.push_back(timeIt([&]() {      // gets time to run code and stores it
                    for (std::size_t i = 0; i < keys.size(); ++i) {
                        map.put(keys[i], static_cast<int>(i));
                    }
                }));
            }
            out << "hash,put," << N << "," << median(times) << "\n";
        }

        // HashMap get
        {
            std::vector<double> times;

            for (int trial = 0; trial < 3; ++trial) {
                HashMap<int> map;

                for (std::size_t i = 0; i < keys.size(); ++i) {
                    map.put(keys[i], static_cast<int>(i));
                }
                std::size_t found = 0;

                times.push_back(timeIt([&]() {
                    for (const std::string& key : keys) {
                        if (map.get(key).has_value()) {     // if for greater accuracy checking if map.get(key) exists
                            found++;
                        }
                    }
                }));
            }
            out << "hash,get," << N << "," << median(times) << "\n";
        }

        // TreeMap put
        {
            std::vector<double> times;

            for (int trial = 0; trial < 3; ++trial) {
                TreeMap<std::string, int> tree;

                times.push_back(timeIt([&]() {
                    for (std::size_t i = 0; i < keys.size(); ++i) {
                        tree.put(keys[i], static_cast<int>(i));
                    }
                }));
            }
            out << "tree,put," << N << "," << median(times) << "\n";
        }

        // TreeMap get
        {
            std::vector<double> times;

            for (int trial = 0; trial < 3; ++trial) {
                TreeMap<std::string, int> tree;

                for (std::size_t i = 0; i < keys.size(); ++i) {
                    tree.put(keys[i], static_cast<int>(i));
                }
                std::size_t found = 0;

                times.push_back(timeIt([&]() {
                    for (const std::string& key : keys) {
                        if (tree.get(key).has_value()) {
                            found++;
                        }
                    }
                }));
            }
            out << "tree,get," << N << "," << median(times) << "\n";
        }
        // END TODO ----------------------------------------------------------------------------------------------------
    }

    std::cout << "Wrote hash_growth.csv, hash_quality.csv, tree_height.csv, timing.csv\n";
    return 0;
}
