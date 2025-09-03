#ifndef DATA_STRUCTURES
#define DATA_STRUCTURES
#include <vector>

class Station;

class Step;

class HeapNode{
public:
    Step* step;
    std::vector<Step*> path;
    HeapNode(Step* s, std::vector<Step*> p);
};

class minHeap{
private:
    int size;
    int capacity;
    std::vector<HeapNode*> heap; 
    
    int getParent(int i);
    int getLeft(int i);
    int getRight(int i);
    void swapNodes(int i, int j);
    void heapify(int i);
public:
    ~minHeap();
    minHeap(int size);
    bool isEmpty() const; 
    HeapNode* pop();
    bool add(HeapNode* entry);
};

#endif //DATA_STRUCTURES