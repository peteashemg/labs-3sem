#include "stack.h"

string stackPush(Container& c, const string& value) {
    SNode* n = new SNode{value};
    n->next = c.shead;
    c.shead = n;
    c.size++;
    return value;
}

string stackPop(Container& c) {
    if (!c.shead) {
        return ERR_EMPTY;
    }
    SNode* n = c.shead;
    string v = n->val;
    c.shead = n->next;
    delete n;
    c.size--;
    return v;
}

string stackPeek(const Container& c) {
    if (!c.shead) {
        return ERR_EMPTY;
    }
    return c.shead->val;
}

string stackShow(const Container& c) {
    if (!c.shead) {
        return "(empty)";
    }
    string s = "top: ";
    for (SNode* n = c.shead; n; n = n->next) {
        s += n->val + " ";
    }
    return s;
}

string stackExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_SPUSH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return stackPush(c, a[0]);
        }
        case OP_SPOP: {
            return stackPop(c);
        }
        case OP_SPEEK: {
            return stackPeek(c);
        }
    }
    return ERR_UNSUPPORTED;
}

// в файле первой записана вершина, поэтому кладём с конца
void stackLoad(Container& c, const vector<string>& t) {
    for (auto it = t.rbegin(); it != t.rend(); ++it) {
        stackPush(c, *it);
    }
}
