#pragma once

#include <stdexcept>
#include <utility>

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* below;

        Node(T value, Node* next) : data(std::move(value)), below(next) {}
    };

    Node* top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(T value) {
        top = new Node(std::move(value), top);
        ++size;
    }

    T pop() {
        if (top == nullptr)
            throw std::runtime_error("Stack is empty!");

        Node* removed = top;
        T data = std::move(removed->data);
        top = removed->below;
        delete removed;
        --size;
        return data;
    }

    const T& peek() const {
        if (top == nullptr)
            throw std::runtime_error("Stack is empty!");

        return top->data;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

    void clear() {
        while (top != nullptr) {
            Node* removed = top;
            top = top->below;
            delete removed;
        }

        size = 0;
    }

    ~Stack() {
        clear();
    }
};