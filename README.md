# Mini-Redis: High-Performance In-Memory Key-Value Store (C++17)

A lightweight, Redis-inspired in-memory key-value database built from scratch in modern C++17. It combines $O(1)$ cache lookups, automatic LRU memory eviction, Min-Heap TTL expiration, and Append-Only File (AOF) persistence.

---

## Project Structure

```text
Mini-Redis/
├── include/
│   ├── LRUCache.h      # Doubly Linked List + Hash Map LRU Cache header
│   └── KVStore.h       # Key-Value Store & Min-Heap TTL header
├── src/
│   ├── LRUCache.cpp    # O(1) get, put, and eviction implementation
│   ├── KVStore.cpp     # SET, GET, DEL, EXPIRE & lazy cleanup logic
│   └── main.cpp        # Interactive CLI, AOF persistence & benchmark
└── README.md