#ifndef STACK_HPP
#define STACK_HPP

#include <cstddef>
#include <stdexcept>

// Bağlı liste ile gerçeklenmiş genel amaçlı yığıt (LIFO).
template <typename Object>
class Node {
public:
    Object item;
    Node<Object>* next;

    Node(const Object& item, Node<Object>* next = nullptr) : item(item), next(next) {}
};

template <typename Object>
class Stack {
private:
    Node<Object>* topOfStack;
    std::size_t count;

public:
    Stack() : topOfStack(nullptr), count(0) {}
    ~Stack() { makeEmpty(); }

    // Düğümler yığıta ait olduğu için kopyalama kapalı.
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool isEmpty() const { return topOfStack == nullptr; }
    std::size_t size() const { return count; }

    void push(const Object& item) {
        topOfStack = new Node<Object>(item, topOfStack);
        ++count;
    }

    void pop() {
        if (isEmpty()) throw std::underflow_error("Stack is empty");
        Node<Object>* tmp = topOfStack;
        topOfStack = topOfStack->next;
        delete tmp;
        --count;
    }

    const Object& top() const {
        if (isEmpty()) throw std::underflow_error("Stack is empty");
        return topOfStack->item;
    }

    void makeEmpty() {
        while (!isEmpty()) pop();
    }
};

#endif
