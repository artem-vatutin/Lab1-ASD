#pragma once
#include <string>
#include <sstream>

struct DynVector {
    std::string* items;
    int count;
    int limit;

    DynVector(int initCap = 8) : count(0), limit(initCap) {
        items = new std::string[limit];
    }
    ~DynVector() { delete[] items; }

    void expand() {
        limit *= 2;
        std::string* fresh = new std::string[limit];
        for (int i = 0; i < count; ++i) fresh[i] = items[i];
        delete[] items;
        items = fresh;
    }

    void append(const std::string& val) {
        if (count >= limit) expand();
        items[count++] = val;
    }

    bool insertAt(int idx, const std::string& val) {
        if (idx < 0 || idx > count) return false;
        if (count >= limit) expand();
        for (int i = count; i > idx; --i) items[i] = items[i - 1];
        items[idx] = val;
        count++;
        return true;
    }

    std::string getAt(int idx) const {
        if (idx < 0 || idx >= count) return "ERR_OUT_OF_RANGE";
        return items[idx];
    }

    bool replaceAt(int idx, const std::string& val) {
        if (idx < 0 || idx >= count) return false;
        items[idx] = val;
        return true;
    }

    bool removeAt(int idx) {
        if (idx < 0 || idx >= count) return false;
        for (int i = idx; i < count - 1; ++i) items[i] = items[i + 1];
        count--;
        return true;
    }

    int length() const { return count; }

    std::string dump() const {
        std::ostringstream out;
        for (int i = 0; i < count; ++i) {
            if (i > 0) out << " ";
            out << items[i];
        }
        return out.str();
    }
};
