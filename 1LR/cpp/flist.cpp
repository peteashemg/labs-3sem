#include "flist.h"
#include "exec.h"

static SNode* findNode(const Container& c, const string& v) {
    for (SNode* n = c.shead; n; n = n->next) {
        if (n->val == v) {
            return n;
        }
    }
    return nullptr;
}

// предшественник ищется обходом с головы
static SNode* pred(const Container& c, SNode* n) {
    SNode* p = nullptr;
    for (SNode* x = c.shead; x && x != n; x = x->next) {
        p = x;
    }
    return p;
}

// вставка после p, p == nullptr значит в голову
static void insertAfter(Container& c, SNode* p, const string& v) {
    SNode* n = new SNode{v};
    if (p) {
        n->next = p->next;
        p->next = n;
    } else {
        n->next = c.shead;
        c.shead = n;
    }
    if (!n->next) {
        c.stail = n;
    }
    c.size++;
}

static void eraseNode(Container& c, SNode* n) {
    SNode* p = pred(c, n);
    if (p) {
        p->next = n->next;
    } else {
        c.shead = n->next;
    }
    if (!n->next) {
        c.stail = p;
    }
    delete n;
    c.size--;
}

string flistPushBack(Container& c, const string& value) {
    insertAfter(c, c.stail, value);
    return value;
}

string flistPushFront(Container& c, const string& value) {
    insertAfter(c, nullptr, value);
    return value;
}

string flistPushBefore(Container& c, const string& target, const string& value) {
    SNode* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    insertAfter(c, pred(c, n), value);
    return value;
}

string flistPushAfter(Container& c, const string& target, const string& value) {
    SNode* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    insertAfter(c, n, value);
    return value;
}

string flistRemove(Container& c, const string& value) {
    SNode* n = findNode(c, value);
    if (!n) {
        return ERR_NF;
    }
    eraseNode(c, n);
    return "OK";
}

string flistRemoveHead(Container& c) {
    if (!c.shead) {
        return ERR_EMPTY;
    }
    eraseNode(c, c.shead);
    return "OK";
}

string flistRemoveTail(Container& c) {
    if (!c.stail) {
        return ERR_EMPTY;
    }
    eraseNode(c, c.stail);
    return "OK";
}

string flistRemoveBefore(Container& c, const string& target) {
    SNode* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    SNode* p = pred(c, n);
    if (!p) {
        return "ERR: no element before";
    }
    eraseNode(c, p);
    return "OK";
}

string flistRemoveAfter(Container& c, const string& target) {
    SNode* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    if (!n->next) {
        return "ERR: no element after";
    }
    eraseNode(c, n->next);
    return "OK";
}

string flistFind(const Container& c, const string& value) {
    int index = 0;
    for (SNode* n = c.shead; n; n = n->next) {
        if (n->val == value) {
            return "TRUE (index " + to_string(index) + ")";
        }
        index++;
    }
    return "FALSE";
}

string flistGetAt(const Container& c, const string& index) {
    int i = 0;
    if (!toIdx(index, c.size, i)) {
        return ERR_RANGE;
    }
    SNode* n = c.shead;
    for (int k = 0; k < i; k++) {
        n = n->next;
    }
    return n->val;
}

string flistShow(const Container& c) {
    string s;
    for (SNode* n = c.shead; n; n = n->next) {
        if (n != c.shead) {
            s += " -> ";
        }
        s += n->val;
    }
    if (s.empty()) {
        return "(empty)";
    }
    return s;
}

string flistExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_PUSH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistPushBack(c, a[0]);
        }
        case OP_PUSHH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistPushFront(c, a[0]);
        }
        case OP_PUSHB: {
            if (a.size() < 2) {
                return ERR_ARGS;
            }
            return flistPushBefore(c, a[0], a[1]);
        }
        case OP_PUSHA: {
            if (a.size() < 2) {
                return ERR_ARGS;
            }
            return flistPushAfter(c, a[0], a[1]);
        }
        case OP_DEL: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistRemove(c, a[0]);
        }
        case OP_DELH: {
            return flistRemoveHead(c);
        }
        case OP_DELT: {
            return flistRemoveTail(c);
        }
        case OP_DELB: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistRemoveBefore(c, a[0]);
        }
        case OP_DELA: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistRemoveAfter(c, a[0]);
        }
        case OP_FIND: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistFind(c, a[0]);
        }
        case OP_GET: {
            return flistShow(c);
        }
        case OP_GETI: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return flistGetAt(c, a[0]);
        }
    }
    return ERR_UNSUPPORTED;
}

void flistLoad(Container& c, const vector<string>& t) {
    for (const auto& v : t) {
        insertAfter(c, c.stail, v);
    }
}
