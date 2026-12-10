#ifndef LLIST_H
#define LLIST_H

#include "types.h"

string llistPushBack(Container& c, const string& value);
string llistPushFront(Container& c, const string& value);
string llistPushBefore(Container& c, const string& target, const string& value);
string llistPushAfter(Container& c, const string& target, const string& value);
string llistRemove(Container& c, const string& value);
string llistRemoveHead(Container& c);
string llistRemoveTail(Container& c);
string llistRemoveBefore(Container& c, const string& target);
string llistRemoveAfter(Container& c, const string& target);
string llistFind(const Container& c, const string& value);
string llistGetAt(const Container& c, const string& index);
string llistShow(const Container& c);
string llistShowReverse(const Container& c);
string llistExec(Container& c, int op, const vector<string>& a);
void llistLoad(Container& c, const vector<string>& t);

#endif
