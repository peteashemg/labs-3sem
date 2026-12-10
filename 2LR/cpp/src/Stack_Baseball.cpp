#include "Stack_Baseball.h"

#include <string>

using namespace std;

Stack::~Stack()
{
    while (top != nullptr)
    {
        StackNode* tmp = top;
        top = top->next;
        delete tmp;
    }
    size = 0;
}

void Stack::push(int value)
{
    StackNode* node = new StackNode;
    node->val = value;
    node->next = top;
    top = node;
    ++size;
}

int Stack::pop()
{
    if (top == nullptr)
        return 0;
    StackNode* tmp = top;
    int value = tmp->val;
    top = top->next;
    delete tmp;
    --size;
    return value;
}

int Stack::peek() const
{
    if (top == nullptr)
        return 0;
    return top->val;
}

bool Stack::empty() const
{
    return top == nullptr;
}

int baseballScore(const vector<string>& ops)
{
    Stack st;
    for (size_t i = 0; i < ops.size(); ++i)
    {
        const string& op = ops[i];
        if (op == "+")
        {
            int a = st.pop();
            int b = st.peek();
            st.push(a);
            st.push(a + b);
        }
        else if (op == "D")
        {
            st.push(st.peek() * 2);
        }
        else if (op == "C")
        {
            st.pop();
        }
        else
        {
            st.push(stoi(op));
        }
    }

    int total = 0;
    while (!st.empty())
        total += st.pop();
    return total;
}
