#ifndef ARRAY_H
#define ARRAY_H

#include "types.h"

// массив
string arrayPush(Container& c, const string& value);
string arrayInsert(Container& c, const string& value, const string& index);
string arrayRemove(Container& c, const string& index);
string arrayGet(const Container& c, const string& index);
string arraySet(Container& c, const string& index, const string& value);
string arrayLength(const Container& c);
string arrayShow(const Container& c);
string arrayExec(Container& c, int op, const vector<string>& a);

#endif
