#pragma once
#include "forward_chain.h"

struct FifoQueue {
    SNode* frontNode;
    SNode* rearNode;
    FifoQueue() : frontNode(nullptr), rearNode(nullptr) {}
    ~FifoQueue() { while (frontNode) dequeue(); }

    void enqueue(const std::string& val) {
        SNode* node = new SNode(val);
        if (!rearNode) { frontNode = rearNode = node; return; }
        rearNode->nextPtr = node;
        rearNode = node;
    }

    std::string dequeue() {
        if (!frontNode) return "ERR_EMPTY";
        SNode* victim = frontNode;
        std::string res = victim->payload;
        frontNode = frontNode->nextPtr;
        if (!frontNode) rearNode = nullptr;
        delete victim;
        return res;
    }

    std::string frontItem() const {
        return frontNode ? frontNode->payload : "ERR_EMPTY";
    }

    std::string dump() const {
        std::ostringstream out;
        SNode* curr = frontNode;
        while (curr) {
            if (curr != frontNode) out << " ";
            out << curr->payload;
            curr = curr->nextPtr;
        }
        return out.str();
    }
};
