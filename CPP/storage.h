#pragma once
#include <map>
#include <string>
#include "vector_arr.h"
#include "forward_chain.h"
#include "double_chain.h"
#include "lifo_stack.h"
#include "fifo_queue.h"
#include "cbt_tree.h"

struct StorageEngine {
    std::map<std::string, DynVector*> arrays;
    std::map<std::string, ForwardChain*> flists;
    std::map<std::string, BidirectionalChain*> llists;
    std::map<std::string, LifoStack*> stacks;
    std::map<std::string, FifoQueue*> queues;
    std::map<std::string, CompleteBinTree*> trees;

    ~StorageEngine();
    void loadFromFile(const std::string& path);
    void saveToFile(const std::string& path) const;
    void executeQuery(const std::string& queryStr, const std::string& filePath);
};
