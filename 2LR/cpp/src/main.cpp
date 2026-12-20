#include "Stack_Baseball.h"
#include "Set_Partition.h"
#include "Array_Subsets.h"
#include "Tree_RightView.h"
#include "HashTable_Convolution.h"
#include "LRU_Cache.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static int runSetFile(const string& file, const string& query)
{
    // файл: целые числа через пробел — начальное множество
    // запрос: SETADD x | SETDEL x | SET_AT x | PRINT
    Set st;
    {
        ifstream in(file);
        if (!in) { cout << "ERR: нет файла " << file << endl; return 1; }
        int v;
        while (in >> v) st.add(v);
    }
    istringstream q(query);
    string op;
    q >> op;
    if (op == "SETADD") { int x; q >> x; st.add(x); cout << "ok" << endl; }
    else if (op == "SETDEL") { int x; q >> x; cout << (st.del(x) ? "ok" : "not found") << endl; }
    else if (op == "SET_AT") { int x; q >> x; cout << (st.contains(x) ? "true" : "false") << endl; }
    else if (op == "PRINT") { st.print(); cout << endl; }
    else { cout << "ERR: неизвестная операция" << endl; return 1; }
    return 0;
}

int main(int argc, char* argv[])
{
    if (argc >= 5 && string(argv[1]) == "--file" && string(argv[3]) == "--query")
        return runSetFile(argv[2], argv[4]);

    // Шаг 1: Бейсбол
    cout << "=== Шаг 1: Бейсбол ===" << endl;
    int n1 = 0;
    cout << "введите количество операций: ";
    cin >> n1;
    vector<string> ops;
    cout << "введите " << n1 << " операций (число, +, D, C):" << endl;
    for (int i = 0; i < n1; ++i)
    {
        string op;
        cin >> op;
        ops.push_back(op);
    }
    try
    {
        cout << "сумма очков: " << baseballScore(ops) << endl;
    }
    catch (const exception& e)
    {
        cout << "ERR: " << e.what() << endl;
    }

    // Шаг 2: разбиение множества
    cout << endl << "=== Шаг 2: Разбиение множества ===" << endl;
    Set s;
    int n2 = 0;
    cout << "введите количество чисел: ";
    cin >> n2;
    cout << "введите " << n2 << " чисел:" << endl;
    for (int i = 0; i < n2; ++i)
    {
        int v;
        cin >> v;
        s.add(v);
    }

    cout << "множество: ";
    s.print();
    cout << endl;

    bool any = false;
    for (int k = 2; k <= (int)s.size(); ++k)
    {
        vector<vector<int>> parts;
        if (!partitionIntoEqualSums(s, k, parts))
            continue;
        any = true;
        cout << "разбиение на " << k << " части (сумма каждой " << s.sum() / k << "):" << endl;
        for (size_t p = 0; p < parts.size(); ++p)
        {
            cout << "  подмножество " << p + 1 << ": {";
            for (size_t i = 0; i < parts[p].size(); ++i)
            {
                if (i > 0) cout << ", ";
                cout << parts[p][i];
            }
            cout << "}" << endl;
        }
    }
    if (!any)
        cout << "ERR: разбиение невозможно" << endl;

    // Шаг 3: все подмножества массива
    cout << endl << "=== Шаг 3: Подмножества массива ===" << endl;
    int n3 = 0;
    cout << "введите количество элементов: ";
    cin >> n3;
    vector<string> arr;
    cout << "введите " << n3 << " элементов:" << endl;
    for (int i = 0; i < n3; ++i)
    {
        string x;
        cin >> x;
        arr.push_back(x);
    }
    vector<vector<string>> subs = allSubsets(arr);
    for (size_t i = 0; i < subs.size(); ++i)
    {
        printSubset(subs[i]);
        cout << endl;
    }

    // Шаг 4: правый вид дерева
    cout << endl << "=== Шаг 4: Правый вид дерева ===" << endl;
    BST tree;
    int n4 = 0;
    cout << "введите количество ключей: ";
    cin >> n4;
    cout << "введите " << n4 << " ключей:" << endl;
    for (int i = 0; i < n4; ++i)
    {
        int k;
        cin >> k;
        tree.insert(k);
    }
    vector<int> view = tree.rightView();
    cout << "правый вид: ";
    for (size_t i = 0; i < view.size(); ++i)
    {
        if (i > 0)
            cout << ", ";
        cout << view[i];
    }
    cout << endl;

    // Шаг 5: хеш-таблица (свёртка)
    cout << endl << "=== Шаг 5: Хеш-таблица ===" << endl;
    int n5 = 0;
    cout << "введите количество пар ключ-значение: ";
    cin >> n5;
    HashTable ht(16, LINEAR_PROBING);
    HashTable ht2(16, DOUBLE_HASHING);
    cout << "введите " << n5 << " пар (ключ значение):" << endl;
    for (int i = 0; i < n5; ++i)
    {
        string key;
        int value;
        cin >> key >> value;
        ht.insert(key, value);
        ht2.insert(key, value);
    }
    int val = 0;
    string q;
    cout << "введите ключ для поиска (линейное пробирование): ";
    cin >> q;
    if (ht.find(q, val))
        cout << q << " -> " << val << endl;
    else
        cout << q << " не найден" << endl;
    cout << "введите ключ для поиска (двойное хеширование): ";
    cin >> q;
    if (ht2.find(q, val))
        cout << q << " (double) -> " << val << endl;
    else
        cout << q << " (double) не найден" << endl;

    // Шаг 6: LRU-кэш
    cout << endl << "=== Шаг 6: LRU-кэш ===" << endl;
    int cap = 0;
    cout << "введите ёмкость кэша: ";
    cin >> cap;
    LRUCache cache(cap);
    int n6 = 0;
    cout << "введите количество команд: ";
    cin >> n6;
    cout << "введите " << n6 << " команд (set k v / get k):" << endl;
    for (int i = 0; i < n6; ++i)
    {
        string cmd;
        cin >> cmd;
        if (cmd == "set")
        {
            int k, v;
            cin >> k >> v;
            cache.set(k, v);
            cout << "set(" << k << ", " << v << ")" << endl;
        }
        else if (cmd == "get")
        {
            int k;
            cin >> k;
            if (cache.get(k, val))
                cout << "get(" << k << ") -> " << val << endl;
            else
                cout << "get(" << k << ") -> -1" << endl;
        }
    }

    return 0;
}
