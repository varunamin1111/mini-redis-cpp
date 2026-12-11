#include "../include/KVStore.h"
#include <algorithm>

KVStore::KVStore(size_t cacheCapacity) : cache(cacheCapacity) {}

long long KVStore::currentTimeSeconds() const {
    using namespace std::chrono;
    return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}

void KVStore::cleanupExpired() {
    long long now = currentTimeSeconds();

    while (!expiryHeap.empty() && expiryHeap.top().expiryTimestamp <= now) {
        ExpiryEntry topEntry = expiryHeap.top();
        expiryHeap.pop();

        auto it = expiryMap.find(topEntry.key);
        if (it != expiryMap.end() && it->second == topEntry.expiryTimestamp) {
            expiryMap.erase(it);
            cache.remove(topEntry.key);
        }
    }
}

void KVStore::set(const std::string& key, const std::string& value) {
    cleanupExpired();
    cache.put(key, value);
}

bool KVStore::get(const std::string& key, std::string& value) {
    cleanupExpired();
    return cache.get(key, value);
}

bool KVStore::del(const std::string& key) {
    cleanupExpired();
    expiryMap.erase(key);
    return cache.remove(key);
}

bool KVStore::expire(const std::string& key, long long ttlSeconds) {
    cleanupExpired();

    std::string tempVal;
   
    if (!cache.get(key, tempVal)) {
        return false;
    }

    if (ttlSeconds <= 0) {
        del(key);
        return true;
    }

    long long expTime = currentTimeSeconds() + ttlSeconds;
    expiryMap[key] = expTime;
    expiryHeap.push({expTime, key});
    return true;
}