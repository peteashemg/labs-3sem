#ifndef ARRAY_SUBSETS_H
#define ARRAY_SUBSETS_H

#include <string>
#include <vector>

// возвращает все подмножества массива (включая пустое)
std::vector<std::vector<std::string>> allSubsets(const std::vector<std::string>& arr);

// печать подмножества в виде {x, y, z}
void printSubset(const std::vector<std::string>& subset);

#endif
