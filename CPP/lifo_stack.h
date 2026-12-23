#pragma once
#include "forward_chain.h"

struct LifoStack {
    SNode* topNode;
    LifoStack() : topNode(nullptr) {}
    ~LifoStack() { while (topNode) popItem(); }

    void pushItem(const std::string& val) {
        SNode* node = new SNode(val);
        node->nextPtr = topNode;
        topNode = node;
    }

    std::string popItem() {
        if (!topNode) return "ERR_EMPTY";
        SNode* victim = topNode;
        std::string res = victim->payload;
        topNode = topNode->nextPtr;
        delete victim;
        return res;
    }

    std::string peekItem() const {
        return topNode ? topNode->payload : "ERR_EMPTY";
    }

    std::string dump() const {
        std::ostringstream out;
        SNode* curr = topNode;
        while (curr) {
            if (curr != topNode) out << " ";
            out << curr->payload;
            curr = curr->nextPtr;
        }
        return out.str();
    }
};
