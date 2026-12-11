#include "../include/KVStore.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <string>

namespace fs = std::filesystem;

static void appendToAOF(const std::string& aofPath, const std::string& commandLine) {
    fs::path p(aofPath);
    if (p.has_parent_path() && !p.parent_path().empty()) {
        fs::create_directories(p.parent_path());
    }

    std::ofstream out(aofPath, std::ios::app);
    if (out.is_open()) {
        out << commandLine << "\n";
    }
}

static void executeCommand(KVStore& store, const std::string& line, bool writeToAOF, const std::string& aofPath, bool silent = false) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
        return;
    }

   
    for (char& c : cmd) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }

    if (cmd == "SET") {
        std::string key, value;
        if (!(iss >> key)) {
            if (!silent) std::cout << "(error) Usage: SET <key> <value>\n";
            return;
        }
        
        std::getline(iss, value);
        if (!value.empty() && value[0] == ' ') {
            value.erase(0, 1);
        }
        if (value.empty()) {
            if (!silent) std::cout << "(error) Value cannot be empty\n";
            return;
        }

        store.set(key, value);
        if (writeToAOF) {
            appendToAOF(aofPath, "SET " + key + " " + value);
        }
        if (!silent) std::cout << "OK\n";
    }
    else if (cmd == "GET") {
        std::string key, value;
        if (!(iss >> key)) {
            if (!silent) std::cout << "(error) Usage: GET <key>\n";
            return;
        }
        if (store.get(key, value)) {
            if (!silent) std::cout << "\"" << value << "\"\n";
        } else {
            if (!silent) std::cout << "(nil)\n";
        }
    }
    else if (cmd == "DEL") {
        std::string key;
        if (!(iss >> key)) {
            if (!silent) std::cout << "(error) Usage: DEL <key>\n";
            return;
        }
        bool removed = store.del(key);
        if (removed && writeToAOF) {
            appendToAOF(aofPath, "DEL " + key);
        }
        if (!silent) std::cout << (removed ? "(integer) 1\n" : "(integer) 0\n");
    }
    else if (cmd == "EXPIRE") {
        std::string key;
        long long seconds;
        if (!(iss >> key >> seconds)) {
            if (!silent) std::cout << "(error) Usage: EXPIRE <key> <seconds>\n";
            return;
        }
        bool ok = store.expire(key, seconds);
        if (ok && writeToAOF) {
            appendToAOF(aofPath, "EXPIRE " + key + " " + std::to_string(seconds));
        }
        if (!silent) std::cout << (ok ? "(integer) 1\n" : "(integer) 0\n");
    }
    else if (cmd == "BENCHMARK") {
        int ops = 100000;
        iss >> ops;
        if (ops <= 0) ops = 100000;

        using namespace std::chrono;
        auto start = high_resolution_clock::now();

        for (int i = 0; i < ops; ++i) {
            std::string k = "bench_key_" + std::to_string(i);
            std::string v = "bench_val_" + std::to_string(i);
            store.set(k, v);
            std::string outVal;
            store.get(k, outVal);
        }

        auto end = high_resolution_clock::now();
        double elapsedMs = duration_cast<microseconds>(end - start).count() / 1000.0;
        double totalOps = ops * 2.0; // SET + GET
        double opsPerSec = (elapsedMs > 0.0) ? (totalOps / (elapsedMs / 1000.0)) : 0.0;

        std::cout << "Completed " << totalOps << " ops (SET+GET) in "
                  << elapsedMs << " ms (" << static_cast<long long>(opsPerSec) << " ops/sec)\n";
    }
    else if (cmd == "HELP") {
        std::cout << "Commands:\n"
                  << "  SET <key> <value>     Store a key-value pair\n"
                  << "  GET <key>             Retrieve value by key\n"
                  << "  DEL <key>             Delete a key\n"
                  << "  EXPIRE <key> <sec>    Set TTL in seconds\n"
                  << "  BENCHMARK [count]     Run speed benchmark (default: 100000)\n"
                  << "  EXIT                  Quit CLI\n";
    }
    else {
        if (!silent) std::cout << "(error) Unknown command '" << cmd << "'. Type HELP.\n";
    }
}

static void loadFromAOF(KVStore& store, const std::string& aofPath) {
    std::ifstream in(aofPath);
    if (!in.is_open()) {
        return;
    }

    std::string line;
    size_t count = 0;
    while (std::getline(in, line)) {
        if (!line.empty()) {
            executeCommand(store, line, false, aofPath, true);
            ++count;
        }
    }
    if (count > 0) {
        std::cout << "[AOF] Loaded " << count << " commands from " << aofPath << "\n";
    }
}

int main() {
    const size_t CACHE_CAPACITY = 10000;
    const std::string AOF_PATH = "data/appendonly.aof";

    KVStore store(CACHE_CAPACITY);
    loadFromAOF(store, AOF_PATH);

    std::cout << "Mini-Redis started (LRU capacity: " << CACHE_CAPACITY << "). Type HELP or EXIT.\n";

    std::string line;
    while (true) {
        std::cout << "mini-redis> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line == "EXIT" || line == "exit") {
            break;
        }
        executeCommand(store, line, true, AOF_PATH, false);
    }

    return 0;
}