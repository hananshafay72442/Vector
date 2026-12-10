#pragma once
#include <cstddef>

template <class T>
class BinarySearchTree
{
private:
    struct Node
    {
        T data;
        Node *left;
        Node *right;

        Node(T value) : data(value), left(nullptr), right(nullptr) {}
    };
    Node *root;

    BinarySearchTree(const BinarySearchTree &tree);

    Node *insert(Node *node, T value)
    {
        if (node == nullptr)
            return new Node(value);
        if (value.id < node->data.id)
            node->left = insert(node->left, value);
        else
            node->right = insert(node->right, value);
        return node;
    }

    /** Replace a node with its child or the next record when deleting it. */
    Node *remove(Node *node, int id)
    {
        if (node == nullptr)
            return nullptr;
        if (id < node->data.id)
            node->left = remove(node->left, id);
        else if (id > node->data.id)
            node->right = remove(node->right, id);
        else
        {
            if (node->left == nullptr || node->right == nullptr)
            {
                Node *child = node->left;
                if (child == nullptr)
                    child = node->right;
                delete node;
                return child;
            }
            Node *next = node->right;
            while (next->left != nullptr)
                next = next->left;
            node->data = next->data;
            node->right = remove(node->right, next->data.id);
        }
        return node;
    }

    void clear(Node *node)
    {
        if (node == nullptr)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}

    T *search(int id)
    {
        Node *temp = root;
        while (temp != nullptr)
        {
            if (id == temp->data.id)
                return &temp->data;
            if (id < temp->data.id)
                temp = temp->left;
            else
                temp = temp->right;
        }
        return nullptr;
    }

    bool insert(T value)
    {
        if (search(value.id) != nullptr)
            return false;
        root = insert(root, value);
        return true;
    }

    bool remove(int id)
    {
        if (search(id) == nullptr)
            return false;
        root = remove(root, id);
        return true;
    }

    bool update(T value)
    {
        T *record = search(value.id);
        if (record == nullptr)
            return false;
        *record = value;
        return true;
    }

    T *getFirst()
    {
        Node *temp = root;
        if (temp == nullptr)
            return nullptr;
        while (temp->left != nullptr)
            temp = temp->left;
        return &temp->data;
    }

    /** Find the next larger ID so records can be visited in order. */
    T *getNext(int id)
    {
        Node *temp = root;
        Node *next = nullptr;
        while (temp != nullptr)
        {
            if (temp->data.id > id)
            {
                next = temp;
                temp = temp->left;
            }
            else
                temp = temp->right;
        }
        if (next == nullptr)
            return nullptr;
        return &next->data;
    }

    ~BinarySearchTree() { clear(root); }
};
