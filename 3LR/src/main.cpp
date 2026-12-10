#include <iostream>

#include "array.hpp"
#include "linked_list.hpp"
#include "stack.hpp"
#include "queue.hpp"
#include "hash_table.hpp"
#include "binary_tree.hpp"

int main() {
    using namespace lab3;

    Array arr{1, 2, 3};
    arr.push_back(4);
    std::cout << "Array size: " << arr.size() << '\n';

    LinkedList list{10, 20, 30};
    list.push_front(5);
    std::cout << "List front: " << list.front() << '\n';

    Stack st{1, 2, 3};
    st.push(4);
    std::cout << "Stack top: " << st.top() << '\n';

    Queue q{1, 2, 3};
    q.push(4);
    std::cout << "Queue front: " << q.front() << '\n';

    HashTable ht{{1, 100}, {2, 200}};
    ht.insert(3, 300);
    std::cout << "HashTable size: " << ht.size() << '\n';

    BinaryTree tree{5, 3, 8, 1, 4};
    tree.insert(7);
    std::cout << "Tree size: " << tree.size() << '\n';

    return 0;
}
