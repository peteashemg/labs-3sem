#include "llist.h"
#include "exec.h"

static Node* findNode(const Container& c, const string& v) {
    for (Node* n = c.head; n; n = n->next) {
        if (n->val == v) {
            return n;
        }
    }
    return nullptr;
}

// вставка после p, p == nullptr значит в голову
static void insertAfter(Container& c, Node* p, const string& v) {
    Node* n = new Node{v};
    n->prev = p;
    if (p) {
        n->next = p->next;
    } else {
        n->next = c.head;
    }
    if (n->next) {
        n->next->prev = n;
    } else {
        c.tail = n;
    }
    if (p) {
        p->next = n;
    } else {
        c.head = n;
    }
    c.size++;
}

static void eraseNode(Container& c, Node* n) {
    if (n->prev) {
        n->prev->next = n->next;
    } else {
        c.head = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    } else {
        c.tail = n->prev;
    }
    delete n;
    c.size--;
}

string llistPushBack(Container& c, const string& value) {
    insertAfter(c, c.tail, value);
    return value;
}

string llistPushFront(Container& c, const string& value) {
    insertAfter(c, nullptr, value);
    return value;
}

string llistPushBefore(Container& c, const string& target, const string& value) {
    Node* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    insertAfter(c, n->prev, value);
    return value;
}

string llistPushAfter(Container& c, const string& target, const string& value) {
    Node* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    insertAfter(c, n, value);
    return value;
}

string llistRemove(Container& c, const string& value) {
    Node* n = findNode(c, value);
    if (!n) {
        return ERR_NF;
    }
    eraseNode(c, n);
    return "OK";
}

string llistRemoveHead(Container& c) {
    if (!c.head) {
        return ERR_EMPTY;
    }
    eraseNode(c, c.head);
    return "OK";
}

string llistRemoveTail(Container& c) {
    if (!c.tail) {
        return ERR_EMPTY;
    }
    eraseNode(c, c.tail);
    return "OK";
}

string llistRemoveBefore(Container& c, const string& target) {
    Node* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    Node* p = n->prev;
    if (!p) {
        return "ERR: no element before";
    }
    eraseNode(c, p);
    return "OK";
}

string llistRemoveAfter(Container& c, const string& target) {
    Node* n = findNode(c, target);
    if (!n) {
        return ERR_NF;
    }
    if (!n->next) {
        return "ERR: no element after";
    }
    eraseNode(c, n->next);
    return "OK";
}

string llistFind(const Container& c, const string& value) {
    int index = 0;
    for (Node* n = c.head; n; n = n->next) {
        if (n->val == value) {
            return "TRUE (index " + to_string(index) + ")";
        }
        index++;
    }
    return "FALSE";
}

string llistGetAt(const Container& c, const string& index) {
    int i = 0;
    if (!toIdx(index, c.size, i)) {
        return ERR_RANGE;
    }
    Node* n = c.head;
    for (int k = 0; k < i; k++) {
        n = n->next;
    }
    return n->val;
}

string llistShow(const Container& c) {
    string s;
    for (Node* n = c.head; n; n = n->next) {
        if (n != c.head) {
            s += " <-> ";
        }
        s += n->val;
    }
    if (s.empty()) {
        return "(empty)";
    }
    return s;
}

string llistShowReverse(const Container& c) {
    string s;
    for (Node* n = c.tail; n; n = n->prev) {
        if (n != c.tail) {
            s += " <-> ";
        }
        s += n->val;
    }
    if (s.empty()) {
        return "(empty)";
    }
    return s;
}

string llistExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_PUSH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistPushBack(c, a[0]);
        }
        case OP_PUSHH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistPushFront(c, a[0]);
        }
        case OP_PUSHB: {
            if (a.size() < 2) {
                return ERR_ARGS;
            }
            return llistPushBefore(c, a[0], a[1]);
        }
        case OP_PUSHA: {
            if (a.size() < 2) {
                return ERR_ARGS;
            }
            return llistPushAfter(c, a[0], a[1]);
        }
        case OP_DEL: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistRemove(c, a[0]);
        }
        case OP_DELH: {
            return llistRemoveHead(c);
        }
        case OP_DELT: {
            return llistRemoveTail(c);
        }
        case OP_DELB: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistRemoveBefore(c, a[0]);
        }
        case OP_DELA: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistRemoveAfter(c, a[0]);
        }
        case OP_FIND: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistFind(c, a[0]);
        }
        case OP_GET: {
            return llistShow(c);
        }
        case OP_GETI: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return llistGetAt(c, a[0]);
        }
        case OP_GETR: {
            return llistShowReverse(c);
        }
    }
    return ERR_UNSUPPORTED;
}

void llistLoad(Container& c, const vector<string>& t) {
    for (const auto& v : t) {
        insertAfter(c, c.tail, v);
    }
}
