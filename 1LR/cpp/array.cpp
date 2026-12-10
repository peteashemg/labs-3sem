#include "array.h"
#include "exec.h"

string arrayPush(Container& c, const string& value) {
    c.arr.push_back(value);
    return value;
}

string arrayInsert(Container& c, const string& value, const string& index) {
    int i = 0;
    if (!toIdx(index, c.arr.size() + 1, i)) {
        return ERR_RANGE;
    }
    c.arr.insert(c.arr.begin() + i, value);
    return value;
}

string arrayRemove(Container& c, const string& index) {
    int i = 0;
    if (!toIdx(index, c.arr.size(), i)) {
        return ERR_RANGE;
    }
    string v = c.arr[i];
    c.arr.erase(c.arr.begin() + i);
    return v;
}

string arrayGet(const Container& c, const string& index) {
    int i = 0;
    if (!toIdx(index, c.arr.size(), i)) {
        return ERR_RANGE;
    }
    return c.arr[i];
}

string arraySet(Container& c, const string& index, const string& value) {
    int i = 0;
    if (!toIdx(index, c.arr.size(), i)) {
        return ERR_RANGE;
    }
    c.arr[i] = value;
    return value;
}

string arrayLength(const Container& c) {
    return to_string(c.arr.size());
}

string arrayShow(const Container& c) {
    string s = "[";
    for (size_t i = 0; i < c.arr.size(); i++) {
        if (i > 0) {
            s += ", ";
        }
        s += c.arr[i];
    }
    return s + "]";
}

string arrayExec(Container& c, int op, const vector<string>& a) {
    switch (op) {
        case OP_MPUSH: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            if (a.size() > 1) {
                return arrayInsert(c, a[0], a[1]);
            }
            return arrayPush(c, a[0]);
        }
        case OP_MDEL: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return arrayRemove(c, a[0]);
        }
        case OP_MGET: {
            if (a.empty()) {
                return ERR_ARGS;
            }
            return arrayGet(c, a[0]);
        }
        case OP_MSET: {
            if (a.size() < 2) {
                return ERR_ARGS;
            }
            return arraySet(c, a[0], a[1]);
        }
        case OP_MLEN: {
            return arrayLength(c);
        }
    }
    return ERR_UNSUPPORTED;
}
