#include "Pathfinding/AbstractSearch.h"
#include <string.h>

typedef ECBase::ECHashMap<unsigned, Pathfinding::AStarSearch::Node> AStarNodeMap;
typedef AStarNodeMap::Base::_Mybase AStarHash;

// These VC8 container members are called out of line in the executable.
template <> void std::vector<unsigned>::resize(size_type, unsigned);
template <> std::vector<unsigned>::iterator std::vector<unsigned>::insert(iterator, const unsigned &);
template <> void AStarHash::clear();
template <> Pathfinding::AStarSearch::Node &AStarNodeMap::Base::operator[](const unsigned &);
template <> Pathfinding::AStarSearch::Node *AStarNodeMap::Find(const unsigned &);

// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch() throw()
{
}

// The heap sift routines pass an empty comparison functor in ECX.
// FUNCTION: 0x00A52350
__declspec(noinline) bool Pathfinding::AStarSearch::IsWorse::operator()(const Pathfinding::AStarSearch::Node &a,
                                                                        const Pathfinding::AStarSearch::Node &b) const
{
    const double epsilon = 0.001f;
    const double upper = b.priority + epsilon;
    if (a.priority > upper)
        return true;
    if (a.priority > b.priority - epsilon && a.priority < upper)
        return a.costSoFar < b.costSoFar - epsilon;
    return false;
}

// FUNCTION: 0x00A52470
int Pathfinding::AStarSearch::NodeState(Quad *out)
{
    unsigned key = out->id;
    Node node = *nodes.Find(key);
    if (node.heapIndex != 0xfffe)
    {
        memcpy(out, &node, sizeof(*out));
        return node.heapIndex == 0xffff;
    }
    return 2;
}

// FUNCTION: 0x00A52570
void Pathfinding::AStarSearch::BuildPath(const Quad *goal, std::vector<unsigned> *route)
{
    unsigned key = goal->id;
    route->push_back(key);
    Quad node;
    node.parent = goal->parent;
    if (node.parent != (unsigned)-1)
    {
        do
        {
            node.id = node.parent;
            if (NodeState(&node) != 1)
                break;
            key = node.id;
            route->push_back(key);
        } while (node.parent != (unsigned)-1);
    }
}

// FUNCTION: 0x00A52BD0
void Pathfinding::AStarSearch::HeapSiftUp(unsigned short index)
{
    IsWorse isWorse;
    for (;;)
    {
        if (index == 0)
        {
            nodes[heap[index]].heapIndex = index;
            return;
        }

        unsigned short parent = (index - 1) / 2;
        const Node &childNode = nodes[heap[index]];
        const Node &parentNode = nodes[heap[parent]];
        if (!isWorse(parentNode, childNode))
        {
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
    if (left >= heap.size())
    {
        nodes[heap[index]].heapIndex = index;
        return;
    }
    unsigned short child;
    if (right >= heap.size())
    {
        child = left;
    }
    else
    {
        const Node &rightNode = nodes[heap[right]];
        const Node &leftNode = nodes[heap[left]];
        if (isWorse(leftNode, rightNode))
        {
            child = right;
        }
        else
        {
            child = left;
        }
    }
    const Node &childNode = nodes[heap[child]];
    const Node &curNode = nodes[heap[index]];
    if (isWorse(curNode, childNode))
    {
        unsigned saved = heap[index];
        heap[index] = heap[child];
        nodes[heap[index]].heapIndex = index;
        heap[child] = saved;
        HeapSiftDown(child);
    }
    else
    {
        nodes[heap[index]].heapIndex = index;
    }
}

// FUNCTION: 0x00A530D0
void Pathfinding::AStarSearch::Clear()
{
    heap.resize(0, 0);
    nodes.clear();
}

// FUNCTION: 0x00A530F0
void Pathfinding::AStarSearch::HeapPop()
{
    nodes[heap[0]].heapIndex = 0xffff;
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty())
        HeapSiftDown(0);
}

// FUNCTION: 0x00A531B0
Pathfinding::Quad *Pathfinding::AStarSearch::HeapFront(Quad *__restrict out)
{
    const Node &node = nodes[heap[0]];
    memcpy(out, &node, sizeof(*out));
    return out;
}

// FUNCTION: 0x00A53200
void Pathfinding::AStarSearch::HeapPush(const Quad &input)
{
    unsigned key = input.id;
    Node node;
    memcpy(&node, &input, sizeof(input));
    node.heapIndex = 0xffff;
    nodes[key] = node;
    key = input.id;
    heap.push_back(key);
    int count = (int)heap.size();
    HeapSiftUp(count - 1);
}

// FUNCTION: 0x00A53290
void Pathfinding::AStarSearch::HeapUpdate(void *input)
{
    const Quad *node = static_cast<const Quad *>(input);
    unsigned key = node->id;
    Node *stored = nodes.Find(key);
    memcpy(stored, node, sizeof(*node));
    HeapSiftUp(stored->heapIndex);
}
