#pragma once

#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <queue>
#include <stack>
#include <functional>

template<typename T>
class Tree {
private:
    struct Node {
        T data;
        std::vector<std::shared_ptr<Node>> children;
        
        Node(const T& val) : data(val) {}
    };
    
    std::shared_ptr<Node> root;
    
    std::shared_ptr<Node> findNode(const std::shared_ptr<Node>& current, const T& value) const {
        if (!current) return nullptr;
        if (current->data == value) return current;
        
        for (const auto& child : current->children) {
            auto found = findNode(child, value);
            if (found) return found;
        }
        return nullptr;
    }
    
    void serializeNode(std::ostream& os, const std::shared_ptr<Node>& node) const {
        if (!node) {
            os << "null ";
            return;
        }
        
        os << node->data << " ";
        os << node->children.size() << " ";
        
        for (const auto& child : node->children) {
            serializeNode(os, child);
        }
    }
    
    std::shared_ptr<Node> deserializeNode(std::istream& is) {
        T data;
        size_t childCount;
        
        if (!(is >> data)) return nullptr;
        is >> childCount;
        
        auto node = std::make_shared<Node>(data);
        node->children.reserve(childCount);
        
        for (size_t i = 0; i < childCount; ++i) {
            auto child = deserializeNode(is);
            if (child) {
                node->children.push_back(child);
            }
        }
        
        return node;
    }
    
    void collectAllNodes(const std::shared_ptr<Node>& node, std::vector<T>& result) const {
        if (!node) return;
        
        result.push_back(node->data);
        for (const auto& child : node->children) {
            collectAllNodes(child, result);
        }
    }

public:
    Tree() = default;
    
    bool add(const T& parentValue, const T& value) {
        if (!root) {
            root = std::make_shared<Node>(value);
            return true;
        }
        
        auto parentNode = findNode(root, parentValue);
        if (!parentNode) return false;
        
        auto newNode = std::make_shared<Node>(value);
        parentNode->children.push_back(newNode);
        return true;
    }
    
    bool remove(const T& value) {
        if (!root) return false;
        
        if (root->data == value) {
            root = nullptr;
            return true;
        }
        
        std::queue<std::shared_ptr<Node>> q;
        q.push(root);
        
        while (!q.empty()) {
            auto current = q.front();
            q.pop();
            
            for (auto it = current->children.begin(); it != current->children.end(); ++it) {
                if ((*it)->data == value) {
                    current->children.erase(it);
                    return true;
                }
                q.push(*it);
            }
        }
        return false;
    }
    
    void saveToFile(const std::string& filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Cannot open file for writing");
        }
        serializeNode(file, root);
    }
    
    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Cannot open file for reading");
        }
        root = deserializeNode(file);
    }
    
    std::vector<T> getAllElements() const {
        std::vector<T> result;
        collectAllNodes(root, result);
        return result;
    }
    
    void printTree(std::ostream& os = std::cout) const {
    if (!root) {
        os << "Tree is empty\n";
        return;
    }
    
    std::function<void(const std::shared_ptr<Node>&, const std::string&)> printNode;
    printNode = [&](const std::shared_ptr<Node>& node, const std::string& prefix) {
        if (!node) return;
        
        os << prefix << node->data << "\n";
        
        for (size_t i = 0; i < node->children.size(); ++i) {
            bool isLast = (i == node->children.size() - 1);
            std::string childPrefix = prefix + (isLast ? "  " : "| ");
            printNode(node->children[i], childPrefix);
        }
    };
    
    printNode(root, "");
}
    
    bool contains(const T& value) const {
        return findNode(root, value) != nullptr;
    }
    
    void clear() {
        root = nullptr;
    }
};

template<typename T, size_t N>
class CircularBuffer {
private:
    std::vector<T> buffer;
    size_t head = 0;
    size_t tail = 0;
    size_t count = 0;
    
public:
    CircularBuffer() : buffer(N) {}
    
    bool push(const T& value) {
        if (count >= N) return false;
        
        buffer[tail] = value;
        tail = (tail + 1) % N;
        ++count;
        return true;
    }
    
    bool pop(T& value) {
        if (count == 0) return false;
        
        value = buffer[head];
        head = (head + 1) % N;
        --count;
        return true;
    }
    
    void saveToFile(const std::string& filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file) return;
        
        file << count << " ";
        for (size_t i = 0; i < count; ++i) {
            size_t idx = (head + i) % N;
            file << buffer[idx] << " ";
        }
    }
    
    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file) return;
        
        clear();
        size_t readCount;
        file >> readCount;
        
        for (size_t i = 0; i < readCount && i < N; ++i) {
            T value;
            if (file >> value) {
                push(value);
            }
        }
    }
    
    void clear() {
        head = tail = count = 0;
    }
    
    bool empty() const { return count == 0; }
    bool full() const { return count == N; }
    size_t size() const { return count; }
    size_t capacity() const { return N; }
};