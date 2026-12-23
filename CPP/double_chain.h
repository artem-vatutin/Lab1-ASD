#pragma once
#include <string>
#include <sstream>

struct DNode {
    std::string payload;
    DNode* nextPtr;
    DNode* prevPtr;
    DNode(const std::string& val) : payload(val), nextPtr(nullptr), prevPtr(nullptr) {}
};

struct BidirectionalChain {
    DNode* first;
    DNode* last;
    BidirectionalChain() : first(nullptr), last(nullptr) {}
    ~BidirectionalChain() { while (first) dropHead(); }

    void addHead(const std::string& val) {
        DNode* node = new DNode(val);
        if (!first) { first = last = node; return; }
        node->nextPtr = first;
        first->prevPtr = node;
        first = node;
    }

    void addTail(const std::string& val) {
        DNode* node = new DNode(val);
        if (!last) { first = last = node; return; }
        node->prevPtr = last;
        last->nextPtr = node;
        last = node;
    }

    bool addAfter(const std::string& target, const std::string& val) {
        DNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr) return false;
        if (curr == last) { addTail(val); return true; }
        DNode* node = new DNode(val);
        node->prevPtr = curr;
        node->nextPtr = curr->nextPtr;
        curr->nextPtr->prevPtr = node;
        curr->nextPtr = node;
        return true;
    }

    bool addBefore(const std::string& target, const std::string& val) {
        DNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr) return false;
        if (curr == first) { addHead(val); return true; }
        DNode* node = new DNode(val);
        node->nextPtr = curr;
        node->prevPtr = curr->prevPtr;
        curr->prevPtr->nextPtr = node;
        curr->prevPtr = node;
        return true;
    }

    bool dropHead() {
        if (!first) return false;
        DNode* victim = first;
        first = first->nextPtr;
        if (first) first->prevPtr = nullptr;
        else last = nullptr;
        delete victim;
        return true;
    }

    bool dropTail() {
        if (!last) return false;
        DNode* victim = last;
        last = last->prevPtr;
        if (last) last->nextPtr = nullptr;
        else first = nullptr;
        delete victim;
        return true;
    }

    bool dropAfter(const std::string& target) {
        DNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr || !curr->nextPtr) return false;
        DNode* victim = curr->nextPtr;
        curr->nextPtr = victim->nextPtr;
        if (victim->nextPtr) victim->nextPtr->prevPtr = curr;
        else last = curr;
        delete victim;
        return true;
    }

    bool dropBefore(const std::string& target) {
        DNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr || !curr->prevPtr) return false;
        DNode* victim = curr->prevPtr;
        curr->prevPtr = victim->prevPtr;
        if (victim->prevPtr) victim->prevPtr->nextPtr = curr;
        else first = curr;
        delete victim;
        return true;
    }

    bool dropByValue(const std::string& val) {
        DNode* curr = first;
        while (curr && curr->payload != val) curr = curr->nextPtr;
        if (!curr) return false;
        if (curr == first) return dropHead();
        if (curr == last) return dropTail();
        curr->prevPtr->nextPtr = curr->nextPtr;
        curr->nextPtr->prevPtr = curr->prevPtr;
        delete curr;
        return true;
    }

    int indexOf(const std::string& val) const {
        DNode* curr = first;
        int pos = 0;
        while (curr) {
            if (curr->payload == val) return pos;
            curr = curr->nextPtr;
            pos++;
        }
        return -1;
    }

    std::string dumpReverse() const {
        std::ostringstream out;
        DNode* curr = last;
        while (curr) {
            if (curr != last) out << " ";
            out << curr->payload;
            curr = curr->prevPtr;
        }
        return out.str();
    }
    std::string dump() const {
        std::ostringstream out;
        DNode* curr = first;
        while (curr) {
            if (curr != first) out << " ";
            out << curr->payload;
            curr = curr->nextPtr;
        }
        return out.str();
    }
};
