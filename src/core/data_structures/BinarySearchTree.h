#pragma once

template <class T, class Key>
class BinarySearchTree
{
private:
    struct Node
    {
        T data;
        Node *left;
        Node *right;

        Node(const T &value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node *root;

    Node *findNode(const Key &key) const
    {
        Node *node = root;

        while (node != nullptr)
        {
            const Key nodeKey = getKey(node->data);

            if (key < nodeKey)
                node = node->left;
            else if (nodeKey < key)
                node = node->right;
            else
                return node;
        }

        return nullptr;
    }

    bool insert(Node *&node, const Key &key, const T &value)
    {
        if (node == nullptr)
        {
            node = new Node(value);
            return true;
        }

        const Key nodeKey = getKey(node->data);

        if (key < nodeKey)
            return insert(node->left, key, value);
        if (nodeKey < key)
            return insert(node->right, key, value);

        return false;
    }

    Node *detachFirst(Node *&node)
    {
        if (node->left != nullptr)
            return detachFirst(node->left);

        Node *first = node;
        node = first->right;
        return first;
    }

    bool remove(Node *&node, const Key &key)
    {
        if (node == nullptr)
            return false;

        const Key nodeKey = getKey(node->data);

        if (key < nodeKey)
            return remove(node->left, key);
        if (nodeKey < key)
            return remove(node->right, key);

        Node *oldNode = node;

        if (oldNode->left == nullptr)
            node = oldNode->right;
        else if (oldNode->right == nullptr)
            node = oldNode->left;
        else
        {
            Node *successor = detachFirst(oldNode->right);
            successor->left = oldNode->left;
            successor->right = oldNode->right;
            node = successor;
        }

        delete oldNode;
        return true;
    }

    void clear(Node *node)
    {
        if (node == nullptr)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

protected:
    virtual Key getKey(const T &value) const = 0;

public:
    BinarySearchTree() : root(nullptr) {}

    BinarySearchTree(const BinarySearchTree &) = delete;
    BinarySearchTree &operator=(const BinarySearchTree &) = delete;

    virtual ~BinarySearchTree()
    {
        clear(root);
    }

    bool insert(const T &value)
    {
        return insert(root, getKey(value), value);
    }

    const T *search(const Key &key) const
    {
        const Node *node = findNode(key);
        if (node == nullptr)
            return nullptr;

        return &node->data;
    }

    bool update(const T &value)
    {
        Node *node = findNode(getKey(value));
        if (node == nullptr)
            return false;

        node->data = value;
        return true;
    }

    bool remove(const Key &key)
    {
        return remove(root, key);
    }

    const T *getFirst() const
    {
        const Node *node = root;
        if (node == nullptr)
            return nullptr;

        while (node->left != nullptr)
            node = node->left;

        return &node->data;
    }

    const T *getNext(const Key &key) const
    {
        const Node *node = root;
        const Node *next = nullptr;

        while (node != nullptr)
        {
            if (key < getKey(node->data))
            {
                next = node;
                node = node->left;
            }
            else
                node = node->right;
        }

        if (next == nullptr)
            return nullptr;

        return &next->data;
    }
};