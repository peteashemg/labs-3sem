#ifndef STACK_BASEBALL_H
#define STACK_BASEBALL_H

#include <string>
#include <vector>

// узел связного списка для стека
struct StackNode {
    int val;
    StackNode* next = nullptr;
};

// стек на связном списке; пустой стек при pop/peek — исключение
class Stack {
public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    Stack(Stack&&) = delete;
    Stack& operator=(Stack&&) = delete;
    ~Stack();

    void push(int value);
    int pop();              // std::underflow_error, если стек пуст
    int peek() const;       // std::underflow_error, если стек пуст
    bool empty() const;
    int size() const;

private:
    StackNode* top_ = nullptr;
    int count_ = 0;
};

// решение задачи "Бейсбол": возвращает сумму очков.
// Бросает std::invalid_argument при неизвестной операции или нехватке очков для "+", "D", "C".
int baseballScore(const std::vector<std::string>& ops);

#endif
