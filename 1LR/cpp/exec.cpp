#include "exec.h"
#include "array.h"
#include "flist.h"
#include "llist.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include <sstream>

static map<string, int> buildTable() {
    map<string, int> t = {
        {"MPUSH", OP_MPUSH},
        {"MDEL", OP_MDEL},
        {"MGET", OP_MGET},
        {"MSET", OP_MSET},
        {"MLEN", OP_MLEN},
        {"LGETR", OP_GETR},
        {"SPUSH", OP_SPUSH},
        {"SPOP", OP_SPOP},
        {"SPEEK", OP_SPEEK},
        {"QPUSH", OP_QPUSH},
        {"QPOP", OP_QPOP},
        {"QPEEK", OP_QPEEK},
        {"TINSERT", OP_TINSERT},
        {"TADD", OP_TADD},
        {"TSEARCH", OP_TSEARCH},
        {"ISMEMBER", OP_TSEARCH},
        {"TFULL", OP_TFULL},
        {"TGET", OP_TGET},
        {"TPREORDER", OP_TPRE},
        {"TINORDER", OP_TIN},
        {"TPOSTORDER", OP_TPOST},
        {"PRINT", OP_PRINT}
    };
    // команды списков одинаковы для односвязного (F) и двусвязного (L)
    const map<string, int> lst = {
        {"PUSH", OP_PUSH},
        {"PUSHH", OP_PUSHH},
        {"PUSHB", OP_PUSHB},
        {"PUSHA", OP_PUSHA},
        {"DEL", OP_DEL},
        {"DELH", OP_DELH},
        {"DELT", OP_DELT},
        {"DELB", OP_DELB},
        {"DELA", OP_DELA},
        {"FIND", OP_FIND},
        {"GET", OP_GET},
        {"GETI", OP_GETI}
    };
    for (const auto& [suffix, op] : lst) {
        for (const char* pre : {"F", "L"}) {
            t[string(pre) + suffix] = op;
        }
    }
    return t;
}

int kindOf(char letter) {
    switch (letter) {
        case 'M': {
            return ARR;
        }
        case 'F': {
            return FLIST;
        }
        case 'L': {
            return LLIST;
        }
        case 'S': {
            return STACK;
        }
        case 'Q': {
            return QUEUE;
        }
        case 'T': {
            return TREE;
        }
    }
    return 0;
}

// команды, которые создают контейнер при первом обращении
static bool creates(int op) {
    switch (op) {
        case OP_MPUSH:
        case OP_PUSH:
        case OP_PUSHH:
        case OP_SPUSH:
        case OP_QPUSH:
        case OP_TINSERT: {
            return true;
        }
    }
    return false;
}

bool toIdx(const string& s, int lim, int& i) {
    try {
        i = stoi(s);
    } catch (...) {
        return false;
    }
    return i >= 0 && i < lim;
}

static string show(const Container& c) {
    switch (c.kind) {
        case ARR: {
            return arrayShow(c);
        }
        case FLIST: {
            return flistShow(c);
        }
        case LLIST: {
            return llistShow(c);
        }
        case STACK: {
            return stackShow(c);
        }
        case QUEUE: {
            return queueShow(c);
        }
        case TREE: {
            return treeShow(c);
        }
    }
    return "";
}

string execute(Db& db, const string& query) {
    static const map<string, int> table = buildTable();
    istringstream in(query);
    vector<string> t;
    string w;
    while (in >> w) {
        t.push_back(w);
    }
    if (t.size() < 2) {
        return "ERR: usage: COMMAND name [args]";
    }

    auto it = table.find(t[0]);
    if (it == table.end()) {
        return "ERR: unknown command " + t[0];
    }
    int op = it->second;
    const string& name = t[1];
    vector<string> a(t.begin() + 2, t.end());

    Container* c = nullptr;
    auto f = db.find(name);
    if (f == db.end()) {
        if (!creates(op)) {
            return "ERR: no such container: " + name;
        }
        c = &db[name];
        c->kind = kindOf(t[0][0]);
    } else {
        c = &f->second;
    }

    // PRINT и ISMEMBER работают с контейнером любого типа
    bool generic = (op == OP_PRINT || t[0] == "ISMEMBER");
    if (!generic && c->kind != kindOf(t[0][0])) {
        return "ERR: wrong container type";
    }
    if (t[0] == "ISMEMBER" && c->kind != TREE) {
        return "ERR: not a tree";
    }
    if (op == OP_PRINT) {
        return show(*c);
    }

    switch (c->kind) {
        case ARR: {
            return arrayExec(*c, op, a);
        }
        case FLIST: {
            return flistExec(*c, op, a);
        }
        case LLIST: {
            return llistExec(*c, op, a);
        }
        case STACK: {
            return stackExec(*c, op, a);
        }
        case QUEUE: {
            return queueExec(*c, op, a);
        }
        case TREE: {
            return treeExec(*c, op, a);
        }
    }
    return ERR_UNSUPPORTED;
}
