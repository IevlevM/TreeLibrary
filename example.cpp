#include "treelib.hpp"
#include <iostream>

int main() {
    std::cout << "=== Working with tree ===\n\n";
    
    Tree<int> tree;
    
    tree.add(0, 1);
    tree.add(1, 2);
    tree.add(1, 3);
    tree.add(2, 4);
    tree.add(2, 5);
    
    std::cout << "Tree structure:\n";
    tree.printTree();
    
    tree.saveToFile("tree.dat");
    std::cout << "\nTree saved as 'tree.dat'\n";
    
    Tree<int> tree2;
    tree2.loadFromFile("tree.dat");
    
    std::cout << "\nUploaded tree:\n";
    tree2.printTree();
    
    tree2.remove(2);
    std::cout << "\nAfter deleting 2:\n";
    tree2.printTree();
    
    std::cout << "\n\n=== Working with buffer ===\n\n";
    
    CircularBuffer<int, 5> buffer;
    
    std::cout << "Add to buffer:\n";
    for (int i = 1; i <= 7; ++i) {
        if (buffer.push(i)) {
            std::cout << "  + " << i << std::endl;
        } else {
            std::cout << "  ! Buffer is full: " << i << std::endl;
        }
    }
    
    buffer.saveToFile("buffer.dat");
    std::cout << "\nBuffer saved as 'buffer.dat'\n";
    
    CircularBuffer<int, 5> buffer2;
    buffer2.loadFromFile("buffer.dat");
    
    std::cout << "\nExtracting from the buffer:\n";
    int value;
    while (buffer2.pop(value)) {
        std::cout << "  - " << value << std::endl;
    }
    
    return 0;
}