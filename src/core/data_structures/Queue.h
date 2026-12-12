#pragma once

#include <stdexcept>
#include <utility>

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;

        Node(T value) : data(std::move(value)), next(nullptr) {}
    };

    Node* front;
    Node* rear;
    int size;

public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(T value) {
        Node* newNode = new Node(std::move(value));

        if (front == nullptr) {
            front = newNode;
        } else {
            rear->next = newNode;
        }

        rear = newNode;
        size++;
    }

    void dequeue() {
        if (front == nullptr) {
            throw std::runtime_error("Queue is empty!");
        }

        Node* oldFront = front;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete oldFront;
        size--;
    }

    const T& peek() const {
        if (front == nullptr) {
            throw std::runtime_error("Queue is empty!");
        }

        return front->data;
    }

    const T& getRear() const {
        if (rear == nullptr) {
            throw std::runtime_error("Queue is empty!");
        }

        return rear->data;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    ~Queue() {
        clear();
    }
};