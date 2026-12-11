#ifndef KVSTORE_H
#define KVSTORE_H

#include "LRUCache.h"
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <chrono>

struct ExpiryEntry {
    long long expiryTimestamp;
    std::string key;

    bool operator>(const ExpiryEntry& other) const {
        return expiryTimestamp > other.expiryTimestamp;
    }
};

class KVStore {
private:
    LRUCache cache;
    std::unordered_map<std::string, long long> expiryMap;
    std::priority_queue<
        ExpiryEntry,
        std::vector<ExpiryEntry>,
        std::greater<ExpiryEntry>
    > expiryHeap;

    long long currentTimeSeconds() const;
    void cleanupExpired();

public:
    explicit KVStore(size_t cacheCapacity);

    void set(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& value);
    bool del(const std::string& key);
    bool expire(const std::string& key, long long ttlSeconds);
};

#endif