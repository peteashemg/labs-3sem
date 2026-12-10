#include "storage.h"
#include "exec.h"
#include "flist.h"
#include "llist.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include <fstream>
#include <sstream>

// значения односвязного или двусвязного списка в порядке от головы
static vector<string> nodeTokens(const Container& c) {
    vector<string> o;
    if (c.kind == LLIST) {
        for (Node* n = c.head; n; n = n->next) {
            o.push_back(n->val);
        }
    } else {
        for (SNode* n = c.shead; n; n = n->next) {
            o.push_back(n->val);
        }
    }
    return o;
}

static void nodeFree(Container& c) {
    if (c.kind == LLIST) {
        Node* n = c.head;
        while (n) {
            Node* next = n->next;
            delete n;
            n = next;
        }
        c.head = nullptr;
        c.tail = nullptr;
    } else {
        SNode* n = c.shead;
        while (n) {
            SNode* next = n->next;
            delete n;
            n = next;
        }
        c.shead = nullptr;
        c.stail = nullptr;
    }
}

// формат файла: буква типа, имя, значения через пробел
void saveDb(const Db& db, const string& file) {
    ofstream out(file);
    for (const auto& [name, c] : db) {
        vector<string> tokens;
        switch (c.kind) {
            case ARR: {
                tokens = c.arr;
                break;
            }
            case TREE: {
                tokens = treeTokens(c);
                break;
            }
            default: {
                tokens = nodeTokens(c);
                break;
            }
        }
        out << "MFLSQT"[c.kind - 1] << " " << name;
        for (const auto& tok : tokens) {
            out << " " << tok;
        }
        out << "\n";
    }
}

bool loadDb(Db& db, const string& file) {
    ifstream in(file);
    if (!in) {
        return false;
    }
    string line;
    while (getline(in, line)) {
        istringstream ls(line);
        string letter, name, tok;
        if (!(ls >> letter >> name)) {
            continue;
        }
        int kind = kindOf(letter[0]);
        if (!kind) {
            continue;
        }
        vector<string> tokens;
        while (ls >> tok) {
            tokens.push_back(tok);
        }
        Container& c = db[name];
        c.kind = kind;
        switch (kind) {
            case ARR: {
                c.arr = tokens;
                break;
            }
            case FLIST: {
                flistLoad(c, tokens);
                break;
            }
            case LLIST: {
                llistLoad(c, tokens);
                break;
            }
            case STACK: {
                stackLoad(c, tokens);
                break;
            }
            case QUEUE: {
                queueLoad(c, tokens);
                break;
            }
            case TREE: {
                treeLoad(c, tokens);
                break;
            }
        }
    }
    return true;
}

void clearDb(Db& db) {
    for (auto& [name, c] : db) {
        nodeFree(c);
        treeFree(c);
    }
    db.clear();
}
