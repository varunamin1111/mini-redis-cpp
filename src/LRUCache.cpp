#include "../include/LRUCache.h"

bool LRUCache::get(const std::string& key, std::string& value) {
    auto it = cacheMap.find(key);
    if (it == cacheMap.end()) {
        return false;
    }
    cacheList.splice(cacheList.begin(), cacheList, it->second);
    value = it->second->second;
    return true;
}

void LRUCache::put(const std::string& key, const std::string& value) {
    if (capacity == 0) {
        return; 
    }

    auto it = cacheMap.find(key);
    if (it != cacheMap.end()) {
        it->second->second = value;
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        return;
    }

    
    if (cacheList.size() >= capacity) {
        const std::string& lruKey = cacheList.back().first;
        cacheMap.erase(lruKey);
        cacheList.pop_back();
    }

    
    cacheList.emplace_front(key, value);
    cacheMap[key] = cacheList.begin();
}

bool LRUCache::remove(const std::string& key) {
    auto it = cacheMap.find(key);
    if (it == cacheMap.end()) {
        return false;
    }

    cacheList.erase(it->second);
    cacheMap.erase(it);
    return true;
}