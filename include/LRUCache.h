#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <iostream>
#include <unordered_map>
#include <list>
#include <string>

class LRUCache {
private:
    size_t capacity;
    std::list<std::pair<std::string, std::string>> cacheList;
    
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> cacheMap;

public:
    LRUCache(size_t cap) : capacity(cap) {}

    bool get(const std::string& key, std::string& value);
    void put(const std::string& key, const std::string& value);
    bool remove(const std::string& key);
    size_t size() const { return cacheList.size(); }
};

#endif