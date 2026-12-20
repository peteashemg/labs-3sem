#include "Stack_Baseball.h"

#include <exception>
#include <stdexcept>
#include <string>

using namespace std;

Stack::~Stack()
{
    while (top_ != nullptr)
    {
        StackNode* tmp = top_;
        top_ = top_->next;
        delete tmp;
    }
    count_ = 0;
}

void Stack::push(int value)
{
    StackNode* node = new StackNode;
    node->val = value;
    node->next = top_;
    top_ = node;
    ++count_;
}

int Stack::pop()
{
    if (top_ == nullptr)
        throw underflow_error("Stack::pop: стек пуст");
    StackNode* tmp = top_;
    int value = tmp->val;
    top_ = top_->next;
    delete tmp;
    --count_;
    return value;
}

int Stack::peek() const
{
    if (top_ == nullptr)
        throw underflow_error("Stack::peek: стек пуст");
    return top_->val;
}

bool Stack::empty() const
{
    return top_ == nullptr;
}

int Stack::size() const
{
    return count_;
}

int baseballScore(const vector<string>& ops)
{
    Stack st;
    for (const string& op : ops)
    {
        if (op == "+")
        {
            if (st.size() < 2)
                throw invalid_argument("операция '+' требует два предыдущих очка");
            int a = st.pop();
            int b = st.peek();
            st.push(a);
            st.push(a + b);
        }
        else if (op == "D")
        {
            if (st.size() < 1)
                throw invalid_argument("операция 'D' требует предыдущее очко");
            st.push(st.peek() * 2);
        }
        else if (op == "C")
        {
            if (st.size() < 1)
                throw invalid_argument("операция 'C' требует предыдущее очко");
            st.pop();
        }
        else
        {
            size_t pos = 0;
            int value = 0;
            try
            {
                value = stoi(op, &pos);
            }
            catch (const exception&)
            {
                throw invalid_argument("неизвестная операция: " + op);
            }
            if (pos != op.size())
                throw invalid_argument("неизвестная операция: " + op);
            st.push(value);
        }
    }

    int total = 0;
    while (!st.empty())
        total += st.pop();
    return total;
}
