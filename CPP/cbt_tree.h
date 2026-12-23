#pragma once
#include <iostream>
#include <queue>
#include <sstream>
#include <iomanip>

struct TreeNode {
    int key;
    TreeNode* leftChild;
    TreeNode* rightChild;
    TreeNode(int k) : key(k), leftChild(nullptr), rightChild(nullptr) {}
};

struct CompleteBinTree {
    TreeNode* rootNode;
    int nodeTotal;
    CompleteBinTree() : rootNode(nullptr), nodeTotal(0) {}
    ~CompleteBinTree() { clearTree(rootNode); }

    void clearTree(TreeNode* node) {
        if (!node) return;
        clearTree(node->leftChild);
        clearTree(node->rightChild);
        delete node;
    }

    void insertKey(int k) {
        TreeNode* fresh = new TreeNode(k);
        nodeTotal++;
        if (!rootNode) { rootNode = fresh; return; }
        int pathMask = 1;
        while ((pathMask << 1) <= nodeTotal) pathMask <<= 1;
        pathMask >>= 1;
        TreeNode* curr = rootNode;
        while (pathMask > 1) {
            if (nodeTotal & pathMask) curr = curr->rightChild;
            else curr = curr->leftChild;
            pathMask >>= 1;
        }
        if (nodeTotal & 1) curr->rightChild = fresh;
        else curr->leftChild = fresh;
    }

    bool searchKey(int k) const {
        if (!rootNode) return false;
        std::queue<TreeNode*> q;
        q.push(rootNode);
        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            if (curr->key == k) return true;
            if (curr->leftChild) q.push(curr->leftChild);
            if (curr->rightChild) q.push(curr->rightChild);
        }
        return false;
    }

    bool verifyComplete() const {
        if (!rootNode) return true;
        std::queue<TreeNode*> q;
        q.push(rootNode);
        bool nullSeen = false;
        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            if (!curr) { nullSeen = true; }
            else {
                if (nullSeen) return false;
                q.push(curr->leftChild);
                q.push(curr->rightChild);
            }
        }
        return true;
    }

    bool verifyFull() const {
        if (!rootNode) return true;
        std::queue<TreeNode*> q;
        q.push(rootNode);
        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            bool hasL = curr->leftChild != nullptr;
            bool hasR = curr->rightChild != nullptr;
            if (hasL != hasR) return false;
            if (hasL) q.push(curr->leftChild);
            if (hasR) q.push(curr->rightChild);
        }
        return true;
    }

    std::string dumpLevelOrder() const {
        if (!rootNode) return "";
        std::ostringstream out;
        std::queue<TreeNode*> q;
        q.push(rootNode);
        bool first = true;
        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            if (!first) out << " ";
            out << curr->key;
            first = false;
            if (curr->leftChild) q.push(curr->leftChild);
            if (curr->rightChild) q.push(curr->rightChild);
        }
        return out.str();
    }

    void printVisual(TreeNode* node, int indent = 0) const {
        if (!node) return;
        if (node->rightChild) printVisual(node->rightChild, indent + 4);
        if (indent) std::cout << std::setw(indent) << ' ';
        std::cout << node->key << "\n";
        if (node->leftChild) printVisual(node->leftChild, indent + 4);
    }
};
