// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Makoa Miner
// SDSU ID: 133675773
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

#include <cstddef>
#include <string>

#include "HashMap.h"

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets)
    // TODO
    //      non defualt constructor, expands parameter list by making an empty hashmap of initialBuckets
    //      initialized to nullptrbuckets while keeping the maps size set to zero

    : buckets_(initialBuckets, nullptr), size_(0) {
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <class V>
HashMap<V>::~HashMap() {
    // TODO
    //      destructor, loops through all buckets sets current to head of bucket (could be a LL) then deletes current
    //      then sets current to next to iterate through bucket

    for (Node* head : buckets_) {
        Node* current = head;

        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    //      updates or inserts a key value pair
    //      if key exists
    //          find the bucket the key belongs to then replace its value starting at the first node in the bucket and
    //          looping to the last till till the node is found or current = nullptr, if found replace the value and
    //          return false to signify key was not inserted in a new node
    //      if key is new
    //          create new node and increase the map size new node becomes first in bucket pointing to old first node
    //          then increases the size of the map before checking if the map is too full, if so increase size by 2x

    std::size_t index = hashString(key) % buckets_.size();

    // if key exists
    for (Node* current = buckets_[index]; current != nullptr; current = current->next) {
        if (current->key == key) {
            current->value = value;
            return false;
        }
    }

    // if key is new (not value of a current node)
    Node* newNode = new Node{key, value, buckets_[index]};
    buckets_[index] = newNode;
    size_++;
    if (loadFactor() > 2.0) {       // uses load factor of 2 to cause fewer rehashes
        rehash(buckets_.size() * 2);
    }
    return true;
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {        //std:optional<V> allows for value to be
                                                                        // returned if found or no value if not
    // TODO
    //      search for a key and return value if found (getter), calculates index through hash function the loops
    //      through node in respective bucket

    std::size_t index = hashString(key) % buckets_.size();
    for (Node* current = buckets_[index]; current != nullptr; current = current->next) {
        if (current->key == key) {
            return current->value;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return std::nullopt;        // returns no value to std::optional<V>
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    //      checks if key exists (getter), calculates key bucket from hash funct then searches nodes in that bucket
    //          true if key is in bucket
    //          false if key is not in bucket

    std::size_t index = hashString(key) % buckets_.size();
    for (Node* current = buckets_[index]; current != nullptr; current = current->next) {
        if (current->key == key) {
            return true;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    //      find if the key is in the map, uses hash function to find bucket then starting at begining checks for key
    //      then moves the pointer previous one past current before deleting and deincramenting size current then
    //      reassigns previous and current
    //          true returned if key is found and removed
    //          false returned if key not found and nothing was removed

    std::size_t index = hashString(key) % buckets_.size();

    Node* previous = nullptr;
    Node* current = buckets_[index];

    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {      // to check if we are at the first node in the bucket
                buckets_[index] = current->next;
            } else {
                previous->next = current->next;
            }

            delete current;
            size_--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO

    return static_cast<double>(size_) / buckets_.size();        // static_cast<double>(size_) converts size_ to a double
    // END TODO --------------------------------------------------------------------------------------------------------
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    //      finds the longest chain by iterating through all buckets and iterating through each node of each bucket
    //      incramenting currentLength for each node we then check if currentLength is greater than longest

    std::size_t longest = 0;

    for (Node* head: buckets_) {
        std::size_t currentLength = 0;

        for (Node* current = head; current != nullptr; current = current->next) {
            currentLength++;
        }

        if (currentLength > longest) {
            longest = currentLength;
        }
        // END TODO --------------------------------------------------------------------------------------------------------
    }
    return longest;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.
    //      we loop through every character of string s function multiplies each previous hash by 31 then adds the ASCII
    //      value of each character to get that hash value
    //          31 chosen as multiple because its standard due to being odd and prime which helps reduce collisions
    //          through non predictable patterns

    std::size_t hash = 0;

    for (char c : s) {
        hash = hash * 31 + c;       // 31 b/c odd and prime and is base for java string hash function, less predicatable
                                    //  pattern = reduced collisions
    }
    return hash;

    // END TODO --------------------------------------------------------------------------------------------------------
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    //      creates a vector of new buckets of newBucketCount length with each bucket empty to start loops through the
    //      old bucket vector with the head of each list per bucket being current and saves the current->next node

    std::vector<Node*> newBuckets(newBucketCount, nullptr);

    for (Node* head : buckets_) {
        Node* current = head;

        while (current != nullptr) {
            Node* next = current->next;

            std::size_t newIndex = hashString(current->key) % newBucketCount;       // calculates position of node in
                                                                                    // new bucket vector

            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;

            current = next;
        }
    }
    // END TODO --------------------------------------------------------------------------------------------------------
    buckets_.swap(newBuckets);      //swaps the old buckets_ with newBuckets allowing buckets_ to access the new vector
}
