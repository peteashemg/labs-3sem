#ifndef STACK_BASEBALL_H
#define STACK_BASEBALL_H

#include <string>
#include <vector>

// узел связного списка для стека
struct StackNode {
    int val;
    StackNode* next = nullptr;
};

// стек на связном списке
class Stack {
public:
    StackNode* top = nullptr;
    int size = 0;

    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    Stack(Stack&&) = delete;
    Stack& operator=(Stack&&) = delete;
    ~Stack();

    void push(int value);
    int pop();
    int peek() const;
    bool empty() const;
};

// решение задачи "Бейсбол": возвращает сумму очков
int baseballScore(const std::vector<std::string>& ops);

#endif
