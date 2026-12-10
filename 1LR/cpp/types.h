#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include <map>
using namespace std;

// коды типов контейнеров
enum Kind { ARR = 1, FLIST, LLIST, STACK, QUEUE, TREE };

// коды команд (списки F и L используют общие коды)
enum Op {
    OP_PRINT = 1,
    OP_MPUSH, OP_MDEL, OP_MGET, OP_MSET, OP_MLEN,
    OP_PUSH, OP_PUSHH, OP_PUSHB, OP_PUSHA,
    OP_DEL, OP_DELH, OP_DELT, OP_DELB, OP_DELA,
    OP_FIND, OP_GET, OP_GETI, OP_GETR,
    OP_SPUSH, OP_SPOP, OP_SPEEK,
    OP_QPUSH, OP_QPOP, OP_QPEEK,
    OP_TINSERT, OP_TADD, OP_TSEARCH, OP_TFULL, OP_TGET, OP_TPRE, OP_TIN, OP_TPOST
};

struct SNode {
    string val;
    SNode* next = nullptr;
};

// узел двусвязного списка
struct Node {
    string val;
    Node* next = nullptr;
    Node* prev = nullptr;
};

// узел binary tree
struct TNode {
    string val;
    TNode* left = nullptr;
    TNode* right = nullptr;
};

struct Container {
    int kind = 0;
    vector<string> arr;  
    SNode* shead = nullptr; // односвязный список
    SNode* stail = nullptr; 
    Node* head = nullptr;   // двусвязный список
    Node* tail = nullptr;   
    TNode* root = nullptr;  // дерево
    int size = 0;
};

typedef map<string, Container> Db;

inline const string ERR_ARGS = "ERR: not enough arguments", ERR_NF = "ERR: not found",
                    ERR_EMPTY = "ERR: empty", ERR_RANGE = "ERR: index out of range",
                    ERR_UNSUPPORTED = "ERR: unsupported";

#endif
