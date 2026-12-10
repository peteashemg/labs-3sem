#include "queue.h"

string queuePush(Container& c, const string& value) {
    SNode* n = new SNode{value};
    if (c.stail) {
        c.stail->next = n;
    } else {
        c.shead = n;
    }
    c.stail = n;
    c.size++;
    return value;
}

string queuePop(Container& c) {
    if (!c.shead) {
        return ERR_EMPTY;
    }
    SNode* n = c.shead;
    string v = n->val;
    c.shead = n->next;
    if (!c.shead) {
        c.stail = nullptr;
    }
    delete n;
    c.size--;
    return v;
}

string queuePeek(const Container& c) {
    if (!c.shead) {
        return ERR_EMPTY;
    }
    return c.shead->val;
}

string queueShow(const Container& c) {
    if (!c.shead) {
        return "(empty)";
    }
    string s = "front: ";
    for (SNode* n = c.shead; n; n = n->next) {
        s += n->val + " ";
    }
    return s;
}

string queueExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_QPUSH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return queuePush(c, a[0]);
        }
        case OP_QPOP: {
            return queuePop(c);
        }
        case OP_QPEEK: {
            return queuePeek(c);
        }
    }
    return ERR_UNSUPPORTED;
}

void queueLoad(Container& c, const vector<string>& t) {
    for (const auto& v : t) {
        queuePush(c, v);
    }
}
