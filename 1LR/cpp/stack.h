#ifndef STACK_H
#define STACK_H

#include "types.h"

// стек
string stackPush(Container& c, const string& value);
string stackPop(Container& c);
string stackPeek(const Container& c);
string stackShow(const Container& c);
string stackExec(Container& c, int op, const vector<string>& a);
void stackLoad(Container& c, const vector<string>& t);

#endif
