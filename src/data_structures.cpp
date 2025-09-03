#include "data_structures.h"
#include "station.h"
#include "step.h"
#include <iostream>

HeapNode::HeapNode(Step* s, std::vector<Step*> p){
    step = s;
    path = p;
}

int minHeap::getParent(int i){return (i - 1) / 2;};

int minHeap::getLeft(int i){return 2 * i + 1;}

int minHeap::getRight(int i){return 2*i + 2;}

minHeap::minHeap(int s){size = 0; capacity = s; heap.resize(s);}

minHeap::~minHeap(){
    for (auto h:heap){
        // delete h;
    }
    // heap.clear();
}

bool minHeap::isEmpty() const {return size <= 0;}

void minHeap::swapNodes(int i, int j){ //std::swap doesn't work because of what I assume is a type mismatch and I do not have enough time to make an overload for it
    HeapNode* temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void minHeap::heapify(int i){
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left]->step->getWeight() < heap[smallest]->step->getWeight())
        smallest = left;
    if (right < size && heap[right]->step->getWeight() < heap[smallest]->step->getWeight())
        smallest = right;

    if (smallest != i) {
        swapNodes(i, smallest);
        heapify(smallest);
    }
}

bool minHeap::add(HeapNode* entry){
    if (size >= capacity) {return false;}
    int i = size; 
    heap[i] = entry;
    size++;

    int j = getParent(i);
    while (i != 0 && heap[j]->step->getWeight() > heap[i]->step->getWeight()){
        swapNodes(i, j);
        i = j;
        j = getParent(i);
    }
    return true;
}

HeapNode* minHeap::pop(){
    //std::cout << "popping step from " << heap[0]->step->getFrom()->getName() 
    //        << " to " << heap[0]->step->getTo()->getName() << std::endl;
    if (size == 0) {return nullptr;} 
    HeapNode* return_value = heap[0];

    HeapNode* highest_value = heap[size - 1];
    heap[0] = highest_value;
    size--;
    heapify(0);

    return return_value;
}