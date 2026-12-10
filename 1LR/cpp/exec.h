#ifndef EXEC_H
#define EXEC_H

#include "types.h"

// разбор и выполнение команд
string execute(Db& db, const string& query);
int kindOf(char letter);
bool toIdx(const string& s, int lim, int& i);

#endif
