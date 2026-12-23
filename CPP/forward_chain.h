#pragma once
#include <string>
#include <sstream>

struct SNode {
    std::string payload;
    SNode* nextPtr;
    SNode(const std::string& val) : payload(val), nextPtr(nullptr) {}
};

struct ForwardChain {
    SNode* first;
    ForwardChain() : first(nullptr) {}
    ~ForwardChain() { while (first) dropHead(); }

    void addHead(const std::string& val) {
        SNode* node = new SNode(val);
        node->nextPtr = first;
        first = node;
    }

    void addTail(const std::string& val) {
        SNode* node = new SNode(val);
        if (!first) { first = node; return; }
        SNode* curr = first;
        while (curr->nextPtr) curr = curr->nextPtr;
        curr->nextPtr = node;
    }

    bool addAfter(const std::string& target, const std::string& val) {
        SNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr) return false;
        SNode* node = new SNode(val);
        node->nextPtr = curr->nextPtr;
        curr->nextPtr = node;
        return true;
    }

    bool addBefore(const std::string& target, const std::string& val) {
        if (!first) return false;
        if (first->payload == target) { addHead(val); return true; }
        SNode* curr = first;
        while (curr->nextPtr && curr->nextPtr->payload != target) curr = curr->nextPtr;
        if (!curr->nextPtr) return false;
        SNode* node = new SNode(val);
        node->nextPtr = curr->nextPtr;
        curr->nextPtr = node;
        return true;
    }

    bool dropHead() {
        if (!first) return false;
        SNode* temp = first;
        first = first->nextPtr;
        delete temp;
        return true;
    }

    bool dropTail() {
        if (!first) return false;
        if (!first->nextPtr) { delete first; first = nullptr; return true; }
        SNode* curr = first;
        while (curr->nextPtr->nextPtr) curr = curr->nextPtr;
        delete curr->nextPtr;
        curr->nextPtr = nullptr;
        return true;
    }

    bool dropAfter(const std::string& target) {
        SNode* curr = first;
        while (curr && curr->payload != target) curr = curr->nextPtr;
        if (!curr || !curr->nextPtr) return false;
        SNode* victim = curr->nextPtr;
        curr->nextPtr = victim->nextPtr;
        delete victim;
        return true;
    }

    bool dropBefore(const std::string& target) {
        if (!first || !first->nextPtr || first->payload == target) return false;
        if (first->nextPtr->payload == target) return dropHead();
        SNode* curr = first;
        while (curr->nextPtr->nextPtr && curr->nextPtr->nextPtr->payload != target) curr = curr->nextPtr;
        if (!curr->nextPtr->nextPtr) return false;
        SNode* victim = curr->nextPtr;
        curr->nextPtr = victim->nextPtr;
        delete victim;
        return true;
    }

    bool dropByValue(const std::string& val) {
        if (!first) return false;
        if (first->payload == val) return dropHead();
        SNode* curr = first;
        while (curr->nextPtr && curr->nextPtr->payload != val) curr = curr->nextPtr;
        if (!curr->nextPtr) return false;
        SNode* victim = curr->nextPtr;
        curr->nextPtr = victim->nextPtr;
        delete victim;
        return true;
    }

    int indexOf(const std::string& val) const {
        SNode* curr = first;
        int pos = 0;
        while (curr) {
            if (curr->payload == val) return pos;
            curr = curr->nextPtr;
            pos++;
        }
        return -1;
    }

    std::string dump() const {
        std::ostringstream out;
        SNode* curr = first;
        while (curr) {
            if (curr != first) out << " ";
            out << curr->payload;
            curr = curr->nextPtr;
        }
        return out.str();
    }
};
