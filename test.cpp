#include "treelib.hpp"
#include <cassert>
#include <iostream>

void testTree() {
    std::cout << "=== Testing tree ===\n\n";
    
    Tree<int> tree;
    
    std::cout << "Test 1: Creating root\n";
    std::cout << "  Adding root with value 100... ";
    assert(tree.add(0, 100));
    std::cout << "OK\n";
    
    std::cout << "  Checking if root 100 exists in tree... ";
    assert(tree.contains(100));
    std::cout << "OK\n\n";
    
    std::cout << "Test 2: Adding child nodes\n";
    std::cout << "  Adding node 200 as child of node 100... ";
    assert(tree.add(100, 200));
    std::cout << "OK\n";
    
    std::cout << "  Adding node 300 as child of node 100... ";
    assert(tree.add(100, 300));
    std::cout << "OK\n";
    
    std::cout << "  Adding node 400 as child of node 200... ";
    assert(tree.add(200, 400));
    std::cout << "OK\n";
    
    std::cout << "  Adding node 500 as child of node 300... ";
    assert(tree.add(300, 500));
    std::cout << "OK\n\n";
    
    std::cout << "Test 3: Checking tree structure\n";
    std::cout << "  Checking if node 200 exists... ";
    assert(tree.contains(200));
    std::cout << "OK\n";
    
    std::cout << "  Checking if node 300 exists... ";
    assert(tree.contains(300));
    std::cout << "OK\n";
    
    std::cout << "  Checking if node 400 exists... ";
    assert(tree.contains(400));
    std::cout << "OK\n";
    
    std::cout << "  Checking if node 500 exists... ";
    assert(tree.contains(500));
    std::cout << "OK\n";
    
    std::cout << "  Checking if non-existent node 999 is absent... ";
    assert(!tree.contains(999));
    std::cout << "OK\n\n";
    
    std::cout << "Test 4: Removing node and its descendants\n";
    std::cout << "  Removing node 200... ";
    assert(tree.remove(200));
    std::cout << "OK\n";
    
    std::cout << "  Checking if removed node 200 is absent... ";
    assert(!tree.contains(200));
    std::cout << "OK\n";
    
    std::cout << "  Checking if child of node 200 (node 400) is also absent... ";
    assert(!tree.contains(400));
    std::cout << "OK\n";
    
    std::cout << "  Checking if parent node 100 still exists... ";
    assert(tree.contains(100));
    std::cout << "OK\n";
    
    std::cout << "  Checking if sibling node 300 still exists... ";
    assert(tree.contains(300));
    std::cout << "OK\n";
    
    std::cout << "  Checking if child of node 300 (node 500) still exists... ";
    assert(tree.contains(500));
    std::cout << "OK\n\n";
    
    std::cout << "Test 5: Tree serialization\n";
    std::cout << "  Saving tree to file test_tree.dat... ";
    tree.saveToFile("test_tree.dat");
    std::cout << "OK\n";
    
    std::cout << "  Creating new tree and loading from file... ";
    Tree<int> tree2;
    tree2.loadFromFile("test_tree.dat");
    std::cout << "OK\n";
    
    std::cout << "  Checking loaded tree:\n";
    std::cout << "    Node 100 exists... ";
    assert(tree2.contains(100));
    std::cout << "OK\n";
    
    std::cout << "    Node 300 exists... ";
    assert(tree2.contains(300));
    std::cout << "OK\n";
    
    std::cout << "    Node 500 exists... ";
    assert(tree2.contains(500));
    std::cout << "OK\n";
    
    std::cout << "    Removed node 200 is absent... ";
    assert(!tree2.contains(200));
    std::cout << "OK\n";
    
    std::cout << "    Removed node 400 is absent... ";
    assert(!tree2.contains(400));
    std::cout << "OK\n";
    
    std::cout << "\n=== Tree test passed successfully ===\n\n";
}

void testBuffer() {
    std::cout << "=== Testing circular buffer ===\n\n";
    
    CircularBuffer<int, 3> buffer;
    
    std::cout << "Test 1: Adding elements to buffer\n";
    std::cout << "  Adding element 10... ";
    assert(buffer.push(10));
    std::cout << "OK\n";
    
    std::cout << "  Adding element 20... ";
    assert(buffer.push(20));
    std::cout << "OK\n";
    
    std::cout << "  Adding element 30... ";
    assert(buffer.push(30));
    std::cout << "OK\n";
    
    std::cout << "  Trying to add element 40 to full buffer... ";
    assert(!buffer.push(40));
    std::cout << "OK (expected failure)\n\n";
    
    std::cout << "Test 2: Removing elements from buffer\n";
    int val;
    
    std::cout << "  Removing first element... ";
    assert(buffer.pop(val) && val == 10);
    std::cout << "OK (got value: " << val << ")\n";
    
    std::cout << "  Removing second element... ";
    assert(buffer.pop(val) && val == 20);
    std::cout << "OK (got value: " << val << ")\n\n";
    
    std::cout << "Test 3: Adding elements after removal\n";
    std::cout << "  Adding element 40... ";
    assert(buffer.push(40));
    std::cout << "OK\n";
    
    std::cout << "  Adding element 50... ";
    assert(buffer.push(50));
    std::cout << "OK\n\n";
    
    std::cout << "Test 4: Buffer serialization\n";
    std::cout << "  Saving buffer to file test_buffer.dat... ";
    buffer.saveToFile("test_buffer.dat");
    std::cout << "OK\n";
    
    std::cout << "  Creating new buffer and loading from file... ";
    CircularBuffer<int, 3> buffer2;
    buffer2.loadFromFile("test_buffer.dat");
    std::cout << "OK\n";
    
    std::cout << "  Checking loaded buffer:\n";
    std::cout << "    Removing first element... ";
    assert(buffer2.pop(val) && val == 30);
    std::cout << "OK (got value: " << val << ")\n";
    
    std::cout << "    Removing second element... ";
    assert(buffer2.pop(val) && val == 40);
    std::cout << "OK (got value: " << val << ")\n";
    
    std::cout << "    Removing third element... ";
    assert(buffer2.pop(val) && val == 50);
    std::cout << "OK (got value: " << val << ")\n";
    
    std::cout << "    Checking if buffer is empty... ";
    assert(buffer2.empty());
    std::cout << "OK\n";
    
    std::cout << "\n=== Buffer test passed successfully ===\n\n";
}

void testTreeOperations() {
    std::cout << "=== Testing tree operations ===\n\n";
    
    Tree<std::string> tree;
    
    std::cout << "Test 1: Adding root node\n";
    std::cout << "  Adding root with value 'root'... ";
    assert(tree.add("", "root"));
    std::cout << "OK\n\n";
    
    std::cout << "Test 2: Trying to add to non-existent parent\n";
    std::cout << "  Trying to add node 'child' to non-existent parent 'invalid'... ";
    assert(!tree.add("invalid", "child"));
    std::cout << "OK (expected failure)\n\n";
    
    std::cout << "Test 3: Trying to remove non-existent element\n";
    std::cout << "  Trying to remove non-existent node 'invalid'... ";
    assert(!tree.remove("invalid"));
    std::cout << "OK (expected failure)\n\n";
    
    std::cout << "Test 4: Operations with empty tree\n";
    Tree<int> emptyTree;
    
    std::cout << "  Trying to remove from empty tree... ";
    assert(!emptyTree.remove(100));
    std::cout << "OK (expected failure)\n";
    
    std::cout << "  Checking for element in empty tree... ";
    assert(!emptyTree.contains(100));
    std::cout << "OK (element absent)\n";
    
    std::cout << "\n=== Tree operations test passed successfully ===\n\n";
}

int main() {
    try {
        std::cout << "========================================\n";
        std::cout << "Starting treelib library tests\n";
        std::cout << "========================================\n\n";
        
        testTree();
        testBuffer();
        testTreeOperations();
        
        std::cout << "========================================\n";
        std::cout << "All tests passed successfully!\n";
        std::cout << "========================================\n";
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n========================================\n";
        std::cerr << "Test error: " << e.what() << std::endl;
        std::cerr << "========================================\n";
        return 1;
    } catch (...) {
        std::cerr << "\n========================================\n";
        std::cerr << "Unknown error in tests\n";
        std::cerr << "========================================\n";
        return 1;
    }
}