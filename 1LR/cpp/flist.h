#ifndef FLIST_H
#define FLIST_H

#include "types.h"

string flistPushBack(Container& c, const string& value);
string flistPushFront(Container& c, const string& value);
string flistPushBefore(Container& c, const string& target, const string& value);
string flistPushAfter(Container& c, const string& target, const string& value);
string flistRemove(Container& c, const string& value);
string flistRemoveHead(Container& c);
string flistRemoveTail(Container& c);
string flistRemoveBefore(Container& c, const string& target);
string flistRemoveAfter(Container& c, const string& target);
string flistFind(const Container& c, const string& value);
string flistGetAt(const Container& c, const string& index);
string flistShow(const Container& c);
string flistExec(Container& c, int op, const vector<string>& a);
void flistLoad(Container& c, const vector<string>& t);

#endif
