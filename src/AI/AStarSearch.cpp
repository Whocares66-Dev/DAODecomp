#include "Pathfinding/AbstractSearch.h"

__declspec(noinline) bool Pathfinding::AStarSearch::IsWorse::operator()(
    const Pathfinding::AStarSearch::Node& a, const Pathfinding::AStarSearch::Node& b) const
{
    const double epsilon = 0.001f;
    const double upper = b.priority + epsilon;
    if (a.priority > upper)
        return true;
    if (a.priority > b.priority - epsilon && a.priority < upper)
        return a.costSoFar < b.costSoFar - epsilon;
    return false;
}

// From src/AI/0x00A4AB30_Pathfinding_AStarSearch_AStarSearch.cpp
// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch() throw() { }

// From src/AI/0x00A52BD0_Pathfinding_AStarSearch_HeapSiftUp.cpp
// FUNCTION: 0x00A52BD0
void Pathfinding::AStarSearch::HeapSiftUp(unsigned short index)
{
    IsWorse isWorse;
    for (;;) {
        if (index == 0) {
            nodes[heap[index]].heapIndex = index;
            return;
        }

        unsigned short parent = (index - 1) / 2;
        const Node& childNode = nodes[heap[index]];
        const Node& parentNode = nodes[heap[parent]];
        if (!isWorse(parentNode, childNode)) {
            nodes[heap[index]].heapIndex = index;
            return;
        }

        unsigned saved = heap[index];
        heap[index] = heap[parent];
        nodes[heap[index]].heapIndex = index;
        heap[parent] = saved;
        index = parent;
    }
}

// FUNCTION: 0x00A52DA0
void Pathfinding::AStarSearch::HeapSiftDown(unsigned short index)
{
    IsWorse isWorse;
    unsigned short left = (unsigned short)(index * 2 + 1);
    unsigned short right = (unsigned short)(index * 2 + 2);
    if (left >= heap.size()) {
        nodes[heap[index]].heapIndex = index;
        return;
    }
    unsigned short child;
    if (right >= heap.size()) {
        child = left;
    } else {
        const Node& rightNode = nodes[heap[right]];
        const Node& leftNode = nodes[heap[left]];
        if (isWorse(leftNode, rightNode)) {
            child = right;
        } else {
            child = left;
        }
    }
    const Node& childNode = nodes[heap[child]];
    const Node& curNode = nodes[heap[index]];
    if (isWorse(curNode, childNode)) {
        unsigned saved = heap[index];
        heap[index] = heap[child];
        nodes[heap[index]].heapIndex = index;
        heap[child] = saved;
        HeapSiftDown(child);
    } else {
        nodes[heap[index]].heapIndex = index;
    }
}
