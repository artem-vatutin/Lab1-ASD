#include "storage.h"
#include <fstream>
#include <vector>

StorageEngine::~StorageEngine() {
    for (auto& p : arrays) delete p.second;
    for (auto& p : flists) delete p.second;
    for (auto& p : llists) delete p.second;
    for (auto& p : stacks) delete p.second;
    for (auto& p : queues) delete p.second;
    for (auto& p : trees) delete p.second;
}

void StorageEngine::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string typeTag, objName;
        iss >> typeTag >> objName;
        std::vector<std::string> tokens;
        std::string tok;
        while (iss >> tok) tokens.push_back(tok);

        if (typeTag == "M") {
            arrays[objName] = new DynVector();
            for (const auto& t : tokens) arrays[objName]->append(t);
        } else if (typeTag == "F") {
            flists[objName] = new ForwardChain();
            for (const auto& t : tokens) flists[objName]->addTail(t);
        } else if (typeTag == "L") {
            llists[objName] = new BidirectionalChain();
            for (const auto& t : tokens) llists[objName]->addTail(t);
        } else if (typeTag == "S") {
            stacks[objName] = new LifoStack();
            for (int i = (int)tokens.size() - 1; i >= 0; --i) stacks[objName]->pushItem(tokens[i]);
        } else if (typeTag == "Q") {
            queues[objName] = new FifoQueue();
            for (const auto& t : tokens) queues[objName]->enqueue(t);
        } else if (typeTag == "T") {
            trees[objName] = new CompleteBinTree();
            for (const auto& t : tokens) trees[objName]->insertKey(std::stoi(t));
        }
    }
}

void StorageEngine::saveToFile(const std::string& path) const {
    std::ofstream out(path);
    for (const auto& p : arrays) out << "M " << p.first << " " << p.second->dump() << "\n";
    for (const auto& p : flists) out << "F " << p.first << " " << p.second->dump() << "\n";
    for (const auto& p : llists) out << "L " << p.first << " " << p.second->dump() << "\n";
    for (const auto& p : stacks) out << "S " << p.first << " " << p.second->dump() << "\n";
    for (const auto& p : queues) out << "Q " << p.first << " " << p.second->dump() << "\n";
    for (const auto& p : trees) out << "T " << p.first << " " << p.second->dumpLevelOrder() << "\n";
}

void StorageEngine::executeQuery(const std::string& queryStr, const std::string& filePath) {
    std::istringstream qss(queryStr);
    std::string cmd, name, arg1, arg2;
    qss >> cmd >> name >> arg1 >> arg2;

    bool modified = false;

    if (cmd == "MPUSH") {
        if (!arrays[name]) arrays[name] = new DynVector();
        arrays[name]->append(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "MPUSHIDX") {
        if (!arrays[name]) arrays[name] = new DynVector();
        if (arrays[name]->insertAt(std::stoi(arg1), arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "MGET") {
        if (arrays[name]) std::cout << arrays[name]->getAt(std::stoi(arg1)) << "\n";
    } else if (cmd == "MSET") {
        if (arrays[name] && arrays[name]->replaceAt(std::stoi(arg1), arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "MDEL") {
        if (arrays[name] && arrays[name]->removeAt(std::stoi(arg1))) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "MLEN") {
        if (arrays[name]) std::cout << arrays[name]->length() << "\n";
    } else if (cmd == "FPUSH") {
        if (!flists[name]) flists[name] = new ForwardChain();
        flists[name]->addHead(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "FPUSHB") {
        if (!flists[name]) flists[name] = new ForwardChain();
        flists[name]->addTail(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "FPUSHAFTER") {
        if (flists[name] && flists[name]->addAfter(arg1, arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "FPUSHBEFORE") {
        if (flists[name] && flists[name]->addBefore(arg1, arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "FDEL") {
        if (flists[name] && flists[name]->dropHead()) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "FDELB" || cmd == "FDELBACK") {
        if (flists[name] && flists[name]->dropTail()) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "FDELAFTER") {
        if (flists[name] && flists[name]->dropAfter(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "FDELBEFORE") {
        if (flists[name] && flists[name]->dropBefore(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "FDELVAL") {
        if (flists[name] && flists[name]->dropByValue(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "FFIND") {
        if (flists[name]) std::cout << "Элемент найден на позиции " << flists[name]->indexOf(arg1) << "\nOK\n";
    } else if (cmd == "LPUSH") {
        if (!llists[name]) llists[name] = new BidirectionalChain();
        llists[name]->addHead(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "LPUSHB") {
        if (!llists[name]) llists[name] = new BidirectionalChain();
        llists[name]->addTail(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "LPUSHAFTER") {
        if (llists[name] && llists[name]->addAfter(arg1, arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "LPUSHBEFORE") {
        if (llists[name] && llists[name]->addBefore(arg1, arg2)) { std::cout << arg2 << "\n"; modified = true; }
    } else if (cmd == "LDEL") {
        if (llists[name] && llists[name]->dropHead()) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "LDELB" || cmd == "LDELBACK") {
        if (llists[name] && llists[name]->dropTail()) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "LDELAFTER") {
        if (llists[name] && llists[name]->dropAfter(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "LDELBEFORE") {
        if (llists[name] && llists[name]->dropBefore(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "LDELVAL") {
        if (llists[name] && llists[name]->dropByValue(arg1)) { std::cout << "OK\n"; modified = true; }
    } else if (cmd == "LFIND") {
        if (llists[name]) std::cout << "Элемент найден на позиции " << llists[name]->indexOf(arg1) << "\nOK\n";
    } else if (cmd == "LPRINTR") {
        if (llists[name]) std::cout << "Lr[" << llists[name]->dumpReverse() << "]\nOK\n";
    } else if (cmd == "SPUSH") {
        if (!stacks[name]) stacks[name] = new LifoStack();
        stacks[name]->pushItem(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "SPOP") {
        if (stacks[name]) { std::cout << stacks[name]->popItem() << "\n"; modified = true; }
    } else if (cmd == "STOP") {
        if (stacks[name]) std::cout << stacks[name]->peekItem() << "\n";
    } else if (cmd == "QPUSH") {
        if (!queues[name]) queues[name] = new FifoQueue();
        queues[name]->enqueue(arg1);
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "QPOP") {
        if (queues[name]) { std::cout << queues[name]->dequeue() << "\n"; modified = true; }
    } else if (cmd == "QGET") {
        if (queues[name]) std::cout << queues[name]->frontItem() << "\n";
    } else if (cmd == "TINSERT") {
        if (!trees[name]) trees[name] = new CompleteBinTree();
        trees[name]->insertKey(std::stoi(arg1));
        std::cout << arg1 << "\n";
        modified = true;
    } else if (cmd == "TFIND") {
        if (trees[name]) {
            int d = trees[name]->findDepth(std::stoi(arg1));
            if (d >= 0) std::cout << "Элемент найден на глубине " << d << "\nOK\n";
            else std::cout << "Не найдено\n";
        }
    } else if (cmd == "ISMEMBER") {
        if (trees[name]) std::cout << (trees[name]->findDepth(std::stoi(arg1)) >= 0 ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "TISCOMPLETE") {
        if (trees[name]) std::cout << (trees[name]->verifyComplete() ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "TISFULL") {
        if (trees[name]) std::cout << (trees[name]->verifyFull() ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "TPRINTTREE") {
        if (trees[name]) { trees[name]->printVisual(trees[name]->rootNode); std::cout << "OK\n"; }
    } else if (cmd == "PRINT" || cmd == "MPRINT" || cmd == "FPRINT" || cmd == "LPRINT" || cmd == "SPRINT" || cmd == "QPRINT" || cmd == "TPRINT") {
        if (arrays.count(name)) std::cout << "M[" << arrays[name]->dump() << "]\nOK\n";
        else if (flists.count(name)) std::cout << "F[" << flists[name]->dump() << "]\nOK\n";
        else if (llists.count(name)) std::cout << "L[" << llists[name]->dump() << "]\nOK\n";
        else if (stacks.count(name)) std::cout << "S[" << stacks[name]->dump() << "]\nOK\n";
        else if (queues.count(name)) std::cout << "Q[" << queues[name]->dump() << "]\nOK\n";
        else if (trees.count(name)) std::cout << "T[" << trees[name]->dumpInOrder() << "]\nOK\n";
    }

    if (modified) saveToFile(filePath);
}
