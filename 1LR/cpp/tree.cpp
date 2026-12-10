#include "tree.h"
#include <queue>

// вставка в первое свободное место при обходе в ширину
static void insertNode(Container& c, const string& v) {
    TNode* n = new TNode{v};
    c.size++;
    if (!c.root) {
        c.root = n;
        return;
    }
    queue<TNode*> q;
    q.push(c.root);
    while (!q.empty()) {
        TNode* x = q.front();
        q.pop();
        if (!x->left) {
            x->left = n;
            return;
        }
        if (!x->right) {
            x->right = n;
            return;
        }
        q.push(x->left);
        q.push(x->right);
    }
}

static TNode* findNode(TNode* r, const string& v) {
    if (!r) {
        return nullptr;
    }
    if (r->val == v) {
        return r;
    }
    TNode* x = findNode(r->left, v);
    if (x) {
        return x;
    }
    return findNode(r->right, v);
}

// full: у каждого узла либо ноль, либо два потомка
static bool isFull(TNode* n) {
    if (!n) {
        return true;
    }
    if (!n->left && !n->right) {
        return true;
    }
    if (!n->left || !n->right) {
        return false;
    }
    return isFull(n->left) && isFull(n->right);
}

static vector<string> levelOrder(TNode* root) {
    vector<string> out;
    if (!root) {
        return out;
    }
    queue<TNode*> q;
    q.push(root);
    while (!q.empty()) {
        TNode* x = q.front();
        q.pop();
        out.push_back(x->val);
        if (x->left) {
            q.push(x->left);
        }
        if (x->right) {
            q.push(x->right);
        }
    }
    return out;
}

// mode: 0 прямой, 1 симметричный, 2 обратный обход
static void walk(TNode* n, int mode, vector<string>& o) {
    if (!n) {
        return;
    }
    if (mode == 0) {
        o.push_back(n->val);
    }
    walk(n->left, mode, o);
    if (mode == 1) {
        o.push_back(n->val);
    }
    walk(n->right, mode, o);
    if (mode == 2) {
        o.push_back(n->val);
    }
}

static string join(const vector<string>& v) {
    string s;
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) {
            s += " ";
        }
        s += v[i];
    }
    if (s.empty()) {
        return "(empty)";
    }
    return s;
}

string treeInsert(Container& c, const string& value) {
    if (value == "#") {
        return "ERR: '#' is reserved";
    }
    insertNode(c, value);
    return value;
}

// side: L или R
string treeAdd(Container& c, const string& parent, const string& side, const string& value) {
    if (value == "#" || (side != "L" && side != "R")) {
        return "ERR: bad arguments";
    }
    TNode* p = findNode(c.root, parent);
    if (!p) {
        return ERR_NF;
    }
    TNode*& slot = (side == "L") ? p->left : p->right;
    if (slot) {
        return "ERR: slot occupied";
    }
    slot = new TNode{value};
    c.size++;
    return value;
}

string treeSearch(const Container& c, const string& value) {
    if (findNode(c.root, value)) {
        return "TRUE";
    }
    return "FALSE";
}

string treeIsFull(const Container& c) {
    if (isFull(c.root)) {
        return "TRUE";
    }
    return "FALSE";
}

string treeLevelOrder(const Container& c) {
    return join(levelOrder(c.root));
}

string treePreOrder(const Container& c) {
    vector<string> o;
    walk(c.root, 0, o);
    return join(o);
}

string treeInOrder(const Container& c) {
    vector<string> o;
    walk(c.root, 1, o);
    return join(o);
}

string treePostOrder(const Container& c) {
    vector<string> o;
    walk(c.root, 2, o);
    return join(o);
}

// дерево повёрнуто набок: правое поддерево сверху
static void printNode(TNode* n, int depth, string& out) {
    if (!n) {
        return;
    }
    printNode(n->right, depth + 1, out);
    out += string(depth * 4, ' ') + n->val + "\n";
    printNode(n->left, depth + 1, out);
}

string treeShow(const Container& c) {
    string s;
    printNode(c.root, 0, s);
    if (s.empty()) {
        return "(empty)";
    }
    s.pop_back();
    return s;
}

string treeExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_TINSERT: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return treeInsert(c, a[0]);
        }
        case OP_TADD: {  // родитель, L или R, значение
            if (a.size() < 3) {
                return ERR_ARGS;
            }
            return treeAdd(c, a[0], a[1], a[2]);
        }
        case OP_TSEARCH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return treeSearch(c, a[0]);
        }
        case OP_TFULL: {
            return treeIsFull(c);
        }
        case OP_TGET: {
            return treeLevelOrder(c);
        }
        case OP_TPRE: {
            return treePreOrder(c);
        }
        case OP_TIN: {
            return treeInOrder(c);
        }
        case OP_TPOST: {
            return treePostOrder(c);
        }
    }
    return ERR_UNSUPPORTED;
}

// в файле дерево хранится прямым обходом, "#" означает пустое место
static void ser(TNode* n, vector<string>& o) {
    if (!n) {
        o.push_back("#");
        return;
    }
    o.push_back(n->val);
    ser(n->left, o);
    ser(n->right, o);
}

static TNode* deser(const vector<string>& t, size_t& i, int& count) {
    if (i >= t.size() || t[i] == "#") {
        i++;
        return nullptr;
    }
    TNode* n = new TNode{t[i++]};
    count++;
    n->left = deser(t, i, count);
    n->right = deser(t, i, count);
    return n;
}

vector<string> treeTokens(const Container& c) {
    vector<string> o;
    ser(c.root, o);
    return o;
}

void treeLoad(Container& c, const vector<string>& t) {
    size_t i = 0;
    c.root = deser(t, i, c.size);
}

static void freeNode(TNode* n) {
    if (!n) {
        return;
    }
    freeNode(n->left);
    freeNode(n->right);
    delete n;
}

void treeFree(Container& c) {
    freeNode(c.root);
    c.root = nullptr;
}
