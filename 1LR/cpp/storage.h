#ifndef STORAGE_H
#define STORAGE_H

#include "types.h"

bool loadDb(Db& db, const string& file);
void saveDb(const Db& db, const string& file);
void clearDb(Db& db);

#endif
