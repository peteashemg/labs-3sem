#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"

// очередь
string queuePush(Container& c, const string& value);
string queuePop(Container& c);
string queuePeek(const Container& c);
string queueShow(const Container& c);
string queueExec(Container& c, int op, const vector<string>& a);
void queueLoad(Container& c, const vector<string>& t);

#endif
