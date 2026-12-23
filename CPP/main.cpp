#include "storage.h"

int main(int argc, char* argv[]) {
    std::string filePath, queryStr;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) filePath = argv[++i];
        else if (arg == "--query" && i + 1 < argc) queryStr = argv[++i];
    }

    if (filePath.empty() || queryStr.empty()) {
        std::cerr << "Usage: ./dbms --file <filename> --query '<COMMAND> <NAME> [ARGS...]'\n";
        return 1;
    }

    StorageEngine db;
    db.loadFromFile(filePath);
    db.executeQuery(queryStr, filePath);
    return 0;
}
