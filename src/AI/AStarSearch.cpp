// Search heap operations and the abstract search that uses them, in executable order.
// Compiling these together lets VC8 copy the Quad returned by HeapFront directly into Search's current node.
#include "PCH/AIPCH.h"
#include "Pathfinding/AbstractSearch.h"
#include <string.h>

static inline Pathfinding::AStarSearch::Node CopyAStarNode(const Pathfinding::AStarSearch::Node &value)
{
    Pathfinding::AStarSearch::Node copy;
    memcpy(&copy.quad, &value.quad, sizeof(copy.quad));
    copy.heapIndex = value.heapIndex;
    return copy;
}

// A* heap index sentinels in .rdata (0x00B59330..0x00B59334).
extern const unsigned int kAStarClosedHeapIndex = 0xFFFF;    // 0x00B59330
extern const unsigned int kAStarUnvisitedHeapIndex = 0xFFFE; // 0x00B59334

// the default Node stores 0xFFFE in its word before the map's constructor (0x00A53020); the map's own
// default value (operator[] 0x00A52B20) has a zero word
static inline Pathfinding::AStarSearch::Node DefaultAStarNode()
{
    Pathfinding::AStarSearch::Node node;
    node.heapIndex = static_cast<unsigned short>(kAStarUnvisitedHeapIndex);
    return node;
}

// The heap sift routines pass an empty comparison functor in ECX.
// FUNCTION: 0x00A52350
bool Pathfinding::AStarSearch::IsWorse::operator()(const Pathfinding::AStarSearch::Node &a,
                                                   const Pathfinding::AStarSearch::Node &b) const
{
    const double epsilon = 0.001f;
    const double upper = b.quad.priority + epsilon;
    if (a.quad.priority > upper)
        return true;
    if (a.quad.priority > b.quad.priority - epsilon && a.quad.priority < upper)
        return a.quad.costSoFar < b.quad.costSoFar - epsilon;
    return false;
}

// FUNCTION: 0x00A52470
int Pathfinding::AStarSearch::NodeState(Quad *out)
{
    unsigned key = out->id;
    Node node = *nodes.Find(key);
    if (node.heapIndex != kAStarUnvisitedHeapIndex)
    {
        *out = node.quad;
        return node.heapIndex == kAStarClosedHeapIndex;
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

// FUNCTION: 0x00A52620 stdext::_Hash<Pathfinding::AStarSearch::Node>::_Hash

// FUNCTION: 0x00A52B20 stdext::hash_map<unsigned int,Pathfinding::AStarSearch::Node>::operator[]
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

// FUNCTION: 0x00A53020
Pathfinding::AStarSearch::AStarSearch() : nodes(0, CopyAStarNode(DefaultAStarNode()))
{
    heap.reserve(0x80);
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
Pathfinding::Quad Pathfinding::AStarSearch::HeapFront()
{
    const Node &node = nodes[heap[0]];
    return node.quad;
}

// FUNCTION: 0x00A53200
void Pathfinding::AStarSearch::HeapPush(const Quad &input)
{
    unsigned key = input.id;
    Node node;
    node.quad = input;
    node.heapIndex = 0xffff;
    nodes[key] = node;
    key = input.id;
    heap.push_back(key);
    int count = (int)heap.size();
    HeapSiftUp(count - 1);
}

// FUNCTION: 0x00A53290
void Pathfinding::AStarSearch::HeapUpdate(const Quad &input)
{
    unsigned key = input.id;
    Node *stored = nodes.Find(key);
    stored->quad = input;
    HeapSiftUp(stored->heapIndex);
}

// From src/AI/0x00A532E0_Pathfinding_AbstractSearch_AbstractSearch.cpp
// FUNCTION: 0x00A532E0
Pathfinding::AbstractSearch::AbstractSearch() : AStarSearch()
{
    neighbours.reserve(0x10);
}

// From src/AI/0x00A53340_Pathfinding_AbstractSearch_PushOpenNode.cpp
// FUNCTION: 0x00A53340
void Pathfinding::AbstractSearch::PushOpenNode(Quad *cur, Quad *node, SearchEnvironment *env, unsigned int goal)
{
    const float currentCost = cur->costSoFar;
    const unsigned nextId = node->id;
    const unsigned currentId = cur->id;
    const float nextCost = node->costSoFar = env->Cost(currentId, nextId, goal) + currentCost;
    const unsigned successorId = node->id;
    const float heuristic = env->Cost(successorId, goal, goal);
    node->priority = heuristic * 1.2f + nextCost;
    node->parent = cur->id;
    HeapPush(*node);
}

// From src/AI/0x00A533C0_Pathfinding_AbstractSearch_RelaxOpenNode.cpp
// FUNCTION: 0x00A533C0
void Pathfinding::AbstractSearch::RelaxOpenNode(Quad *cur, Quad *node, SearchEnvironment *env, unsigned int goal)
{
    const float currentCost = cur->costSoFar;
    const unsigned int nextId = node->id;
    const unsigned int currentId = cur->id;
    const float nextCost = currentCost + env->Cost(currentId, nextId, goal);
    if (node->costSoFar > nextCost)
    {
        node->priority -= node->costSoFar - nextCost;
        node->costSoFar = nextCost;
        node->parent = cur->id;
        HeapUpdate(*node);
    }
}

// From src/AI/0x00A53440_Pathfinding_AbstractSearch_Search.cpp
// FUNCTION: 0x00A53440
void Pathfinding::AbstractSearch::Search(SearchEnvironment *env, unsigned start, unsigned goal,
                                         std::vector<unsigned> *route, EC::ITimer *timer, float timeLimit)
{
    if (timer)
    {
        timer->Update(0.0f);
    }
    bool timedOut = false;
    Clear();
    Quad current;
    current.priority = env->Cost(start, goal, goal);
    current.costSoFar = 0.0f;
    current.id = start;
    current.parent = -1;
    expanded = 0;
    route->resize(0, 0);
    HeapPush(current);
    while (!timedOut)
    {
        current = HeapFront();
        const unsigned id = current.id;
        HeapPop();
        ++expanded;
        if (id == goal)
        {
            BuildPath(&current, route);
            break;
        }
        neighbours.resize(0, 0);
        env->GetSuccessors(id, &neighbours);
        std::vector<unsigned>::iterator it;
        for (it = neighbours.begin(); it != neighbours.end(); ++it)
        {
            Quad next;
            next.id = *it;
            switch (NodeState(&next))
            {
            case 0:
                RelaxOpenNode(&current, &next, env, goal);
                break;
            case 2:
                PushOpenNode(&current, &next, env, goal);
                break;
            }
            if (timer && timer->SinceUpdate() > timeLimit)
            {
                timedOut = true;
                break;
            }
        }
        if (heap.size() <= 0)
            break;
    }
    Clear();
}
