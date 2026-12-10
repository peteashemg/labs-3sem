#ifndef TREE_H
#define TREE_H

#include "types.h"

string treeInsert(Container& c, const string& value);
string treeAdd(Container& c, const string& parent, const string& side, const string& value);
string treeSearch(const Container& c, const string& value);
string treeIsFull(const Container& c);
string treeLevelOrder(const Container& c);
string treePreOrder(const Container& c);
string treeInOrder(const Container& c);
string treePostOrder(const Container& c);
string treeShow(const Container& c);
string treeExec(Container& c, int op, const vector<string>& a);
void treeLoad(Container& c, const vector<string>& t);
vector<string> treeTokens(const Container& c);
void treeFree(Container& c);

#endif
