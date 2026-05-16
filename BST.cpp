#include "BST.h"
#include <iostream>
#include <stack>

// ==================== NODE ====================

BinarySearchTree::Node::Node(Key key, Value value, Node* parent, Node* left, Node* right)
    : keyValuePair({key, value}), parent(parent), left(left), right(right) {}

BinarySearchTree::Node::Node(const Node& other)
    : keyValuePair(other.keyValuePair), parent(nullptr), left(nullptr), right(nullptr) {}

bool BinarySearchTree::Node::operator==(const Node& other) const {
    return keyValuePair.first == other.keyValuePair.first;
}

void BinarySearchTree::Node::output_node_tree() const {
    if (left) left->output_node_tree();
    std::cout << "(" << keyValuePair.first << ", " << keyValuePair.second << ") ";
    if (right) right->output_node_tree();
}

void BinarySearchTree::Node::insert(const Key& key, const Value& value) {
    if (key < keyValuePair.first) {
        if (left) {
            left->insert(key, value);
        } else {
            left = new Node(key, value, this);
        }
    } else if (key > keyValuePair.first) {
        if (right) {
            right->insert(key, value);
        } else {
            right = new Node(key, value, this);
        }
    } else {
        keyValuePair.second = value;
    }
}

void BinarySearchTree::Node::erase(const Key& key) {
    if (key < keyValuePair.first) {
        if (left) left->erase(key);
    } else if (key > keyValuePair.first) {
        if (right) right->erase(key);
    } else {
        if (!left && !right) {
            if (parent) {
                if (parent->left == this) parent->left = nullptr;
                else parent->right = nullptr;
            }
            delete this;
        } else if (left && !right) {
            if (parent) {
                if (parent->left == this) parent->left = left;
                else parent->right = left;
            }
            left->parent = parent;
            delete this;
        } else if (!left && right) {
            if (parent) {
                if (parent->left == this) parent->left = right;
                else parent->right = right;
            }
            right->parent = parent;
            delete this;
        } else {
            Node* minNode = right;
            while (minNode->left) minNode = minNode->left;
            keyValuePair = minNode->keyValuePair;
            right->erase(minNode->keyValuePair.first);
        }
    }
}

// ==================== КОНСТРУКТОРЫ И ДЕСТРУКТОР ====================

BinarySearchTree::BinarySearchTree(const BinarySearchTree& other) : _size(other._size) {
    if (!other._root) {
        _root = nullptr;
        return;
    }
    
    // Рекурсивное копирование (через лямбду)
    std::function<Node*(const Node*, Node*)> copyNode = [&](const Node* node, Node* parent) -> Node* {
        if (!node) return nullptr;
        Node* newNode = new Node(node->keyValuePair.first, node->keyValuePair.second, parent);
        newNode->left = copyNode(node->left, newNode);
        newNode->right = copyNode(node->right, newNode);
        return newNode;
    };
    
    _root = copyNode(other._root, nullptr);
}

BinarySearchTree& BinarySearchTree::operator=(const BinarySearchTree& other) {
    if (this != &other) {
        this->~BinarySearchTree();
        new (this) BinarySearchTree(other);
    }
    return *this;
}

BinarySearchTree::BinarySearchTree(BinarySearchTree&& other) noexcept
    : _size(other._size), _root(other._root) {
    other._size = 0;
    other._root = nullptr;
}

BinarySearchTree& BinarySearchTree::operator=(BinarySearchTree&& other) noexcept {
    if (this != &other) {
        this->~BinarySearchTree();
        _size = other._size;
        _root = other._root;
        other._size = 0;
        other._root = nullptr;
    }
    return *this;
}

BinarySearchTree::~BinarySearchTree() {
    if (!_root) return;
    
    std::stack<Node*> nodes;
    nodes.push(_root);
    
    while (!nodes.empty()) {
        Node* node = nodes.top();
        nodes.pop();
        if (node->left) nodes.push(node->left);
        if (node->right) nodes.push(node->right);
        delete node;
    }
}

// ==================== ОСНОВНЫЕ ОПЕРАЦИИ ====================

void BinarySearchTree::insert(const Key& key, const Value& value) {
    if (!_root) {
        _root = new Node(key, value);
    } else {
        _root->insert(key, value);
    }
    _size++;
}

void BinarySearchTree::erase(const Key& key) {
    if (!_root) return;
    
    Node* current = _root;
    while (current) {
        if (key < current->keyValuePair.first) {
            current = current->left;
        } else if (key > current->keyValuePair.first) {
            current = current->right;
        } else {
            break;
        }
    }
    
    if (!current) return;
    
    Node* parent = current->parent;
    
    if (!current->left && !current->right) {
        if (parent) {
            if (parent->left == current) parent->left = nullptr;
            else parent->right = nullptr;
        } else {
            _root = nullptr;
        }
        delete current;
    } else if (current->left && !current->right) {
        if (parent) {
            if (parent->left == current) parent->left = current->left;
            else parent->right = current->left;
        } else {
            _root = current->left;
        }
        current->left->parent = parent;
        delete current;
    } else if (!current->left && current->right) {
        if (parent) {
            if (parent->left == current) parent->left = current->right;
            else parent->right = current->right;
        } else {
            _root = current->right;
        }
        current->right->parent = parent;
        delete current;
    } else {
        Node* minNode = current->right;
        while (minNode->left) minNode = minNode->left;
        current->keyValuePair = minNode->keyValuePair;
        
        if (minNode->parent->left == minNode) minNode->parent->left = minNode->right;
        else minNode->parent->right = minNode->right;
        if (minNode->right) minNode->right->parent = minNode->parent;
        delete minNode;
    }
    
    _size--;
}

BinarySearchTree::Iterator BinarySearchTree::find(const Key& key) {
    Node* current = _root;
    while (current) {
        if (key < current->keyValuePair.first) {
            current = current->left;
        } else if (key > current->keyValuePair.first) {
            current = current->right;
        } else {
            return Iterator(current);
        }
    }
    return end();
}

BinarySearchTree::ConstIterator BinarySearchTree::find(const Key& key) const {
    Node* current = _root;
    while (current) {
        if (key < current->keyValuePair.first) {
            current = current->left;
        } else if (key > current->keyValuePair.first) {
            current = current->right;
        } else {
            return ConstIterator(current);
        }
    }
    return cend();
}

// ==================== MIN / MAX ====================

BinarySearchTree::ConstIterator BinarySearchTree::min() const {
    if (!_root) return cend();
    Node* current = _root;
    while (current->left) current = current->left;
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::max() const {
    if (!_root) return cend();
    Node* current = _root;
    while (current->right) current = current->right;
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::min(const Key& key) const {
    Node* current = _root;
    Node* result = nullptr;
    
    while (current) {
        if (current->keyValuePair.first >= key) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    if (result) return ConstIterator(result);
    return cend();
}

BinarySearchTree::ConstIterator BinarySearchTree::max(const Key& key) const {
    Node* current = _root;
    Node* result = nullptr;
    
    while (current) {
        if (current->keyValuePair.first <= key) {
            result = current;
            current = current->right;
        } else {
            current = current->left;
        }
    }
    
    if (result) return ConstIterator(result);
    return cend();
}

// ==================== ИТЕРАТОРЫ ====================

// Вспомогательные функции для навигации (встроены прямо в операторы)
BinarySearchTree::Iterator::Iterator(Node* node) : _node(node) {}

std::pair<Key, Value>& BinarySearchTree::Iterator::operator*() {
    return _node->keyValuePair;
}

const std::pair<Key, Value>& BinarySearchTree::Iterator::operator*() const {
    return _node->keyValuePair;
}

std::pair<Key, Value>* BinarySearchTree::Iterator::operator->() {
    return &_node->keyValuePair;
}

const std::pair<Key, Value>* BinarySearchTree::Iterator::operator->() const {
    return &_node->keyValuePair;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator++() {
    if (!_node) return *this;
    
    if (_node->right) {
        _node = _node->right;
        while (_node->left) _node = _node->left;
    } else {
        while (_node->parent && _node == _node->parent->right) {
            _node = _node->parent;
        }
        _node = _node->parent;
    }
    return *this;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator++(int) {
    Iterator temp = *this;
    ++(*this);
    return temp;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator--() {
    if (!_node) return *this;
    
    if (_node->left) {
        _node = _node->left;
        while (_node->right) _node = _node->right;
    } else {
        while (_node->parent && _node == _node->parent->left) {
            _node = _node->parent;
        }
        _node = _node->parent;
    }
    return *this;
}

BinarySearchTree::Iterator BinarySearchTree::Iterator::operator--(int) {
    Iterator temp = *this;
    --(*this);
    return temp;
}

bool BinarySearchTree::Iterator::operator==(const Iterator& other) const {
    return _node == other._node;
}

bool BinarySearchTree::Iterator::operator!=(const Iterator& other) const {
    return _node != other._node;
}

// ==================== CONST ITERATOR ====================

BinarySearchTree::ConstIterator::ConstIterator(const Node* node) : _node(node) {}

const std::pair<Key, Value>& BinarySearchTree::ConstIterator::operator*() const {
    return _node->keyValuePair;
}

const std::pair<Key, Value>* BinarySearchTree::ConstIterator::operator->() const {
    return &_node->keyValuePair;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator++() {
    if (!_node) return *this;
    
    if (_node->right) {
        _node = _node->right;
        while (_node->left) _node = _node->left;
    } else {
        while (_node->parent && _node == _node->parent->right) {
            _node = _node->parent;
        }
        _node = _node->parent;
    }
    return *this;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator++(int) {
    ConstIterator temp = *this;
    ++(*this);
    return temp;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator--() {
    if (!_node) return *this;
    
    if (_node->left) {
        _node = _node->left;
        while (_node->right) _node = _node->right;
    } else {
        while (_node->parent && _node == _node->parent->left) {
            _node = _node->parent;
        }
        _node = _node->parent;
    }
    return *this;
}

BinarySearchTree::ConstIterator BinarySearchTree::ConstIterator::operator--(int) {
    ConstIterator temp = *this;
    --(*this);
    return temp;
}

bool BinarySearchTree::ConstIterator::operator==(const ConstIterator& other) const {
    return _node == other._node;
}

bool BinarySearchTree::ConstIterator::operator!=(const ConstIterator& other) const {
    return _node != other._node;
}

// ==================== BEGIN / END ====================

BinarySearchTree::Iterator BinarySearchTree::begin() {
    if (!_root) return end();
    Node* current = _root;
    while (current->left) current = current->left;
    return Iterator(current);
}

BinarySearchTree::Iterator BinarySearchTree::end() {
    return Iterator(nullptr);
}

BinarySearchTree::ConstIterator BinarySearchTree::cbegin() const {
    if (!_root) return cend();
    Node* current = _root;
    while (current->left) current = current->left;
    return ConstIterator(current);
}

BinarySearchTree::ConstIterator BinarySearchTree::cend() const {
    return ConstIterator(nullptr);
}

// ==================== EQUAL RANGE ====================

std::pair<BinarySearchTree::Iterator, BinarySearchTree::Iterator>
BinarySearchTree::equalRange(const Key& key) {
    Iterator first = find(key);
    Iterator last = first;

    if (first == end()) {
        return {end(), end()};
    }
    
    Node* current = _root;
    Node* greater = nullptr;
    while (current) {
        if (key < current->keyValuePair.first) {
            greater = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    if (greater) {
        last = Iterator(greater);
    } else {
        last = end();
    }
    
    return {first, last};
}

std::pair<BinarySearchTree::ConstIterator, BinarySearchTree::ConstIterator>
BinarySearchTree::equalRange(const Key& key) const {
    auto result = const_cast<BinarySearchTree*>(this)->equalRange(key);
    return {ConstIterator(result.first.getNode()), ConstIterator(result.second.getNode())};
}

// ==================== ВСПОМОГАТЕЛЬНЫЕ ====================

size_t BinarySearchTree::size() const {
    return _size;
}

void BinarySearchTree::output_tree() {
    if (_root) {
        _root->output_node_tree();
        std::cout << std::endl;
    }
}
