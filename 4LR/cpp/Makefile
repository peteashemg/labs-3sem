# Сборка заданий ЛР №4 на C++17.
# Требуется компилятор с поддержкой C++17 (clang++ на macOS, g++ на Linux).
CXX ?= c++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pthread

all: part1 part2 part3

part1: common/utils.cpp sync/sync_primitives.cpp sync/workload.cpp sync/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

part2: common/utils.cpp employees/employee.cpp employees/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

part3: common/utils.cpp banker/banker.cpp banker/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f part1 part2 part3 result_variant19.txt

.PHONY: all clean
