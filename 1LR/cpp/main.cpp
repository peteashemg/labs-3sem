#include "exec.h"
#include "storage.h"
#include <iostream>

// один запрос:  ./dbms --file file.data --query 'SPUSH mystack item'
// интерактивно: ./dbms [--file file.data], выход по exit
int main(int argc, char** argv) {
    string file = "file.data";
    string query;
    for (int i = 1; i + 1 < argc; i += 2) {
        string key = argv[i];
        if (key == "--file") {
            file = argv[i + 1];
        } else if (key == "--query") {
            query = argv[i + 1];
        }
    }

    Db db;
    if (!loadDb(db, file)) {
        cerr << "файл " << file << " не найден, будет создан новый\n";
    }

    if (!query.empty()) {
        cout << execute(db, query) << endl;
        saveDb(db, file);
        clearDb(db);
        return 0;
    }

    cout << "файл данных: " << file << ", введите команду (exit - выход)\n";
    string line;
    while (cout << "> " && getline(cin, line)) {
        if (line == "exit" || line == "quit") {
            break;
        }
        if (line.empty() || line[0] == '#') {
            continue;  // комментарии пропускаем
        }
        cout << execute(db, line) << "\n";
        saveDb(db, file);
    }
    clearDb(db);
    return 0;
}
