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
typedef AStarNodeMap::Base AStarNodeTable;
template __declspec(noinline) AStarNodeTable::hash_map(const key_compare &, const allocator_type &);

template <>
__forceinline AStarNodeMap::ECHashMap(const unsigned &key, const Pathfinding::AStarSearch::Node &value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(key), defaultValue(value)
{
}

static __forceinline Pathfinding::AStarSearch::Node CopyAStarNode(const Pathfinding::AStarSearch::Node &value)
{
    Pathfinding::AStarSearch::Node copy;
    memcpy(&copy, &value, sizeof(Pathfinding::Quad));
    copy.heapIndex = value.heapIndex;
    return copy;
}

// the default Node stores 0xFFFE in its word before the map's constructor (0x00A53020); the map's own
// default value (operator[] 0x00A52B20) has a zero word
static __forceinline Pathfinding::AStarSearch::Node DefaultAStarNode()
{
    Pathfinding::AStarSearch::Node node;
    node.heapIndex = 0xfffe;
    return node;
}

// FUNCTION: 0x00A53020
Pathfinding::AStarSearch::AStarSearch() : nodes(0, CopyAStarNode(DefaultAStarNode()))
{
    heap.reserve(0x80);
}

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

// From src/AI/0x00A50FC0_Pathfinding_MapAbstractionBuilder_BuildSuperLevel.cpp
void __cdecl operator delete(void *) throw();
#include "Pathfinding/MapAbstraction.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "Pathfinding/MapAbstractionBuilder.h"
namespace ECMemory
{
}

namespace Pathfinding
{
struct EdgeRef
{
    unsigned short block;
    unsigned short entrance;
};
typedef std::vector<Block> EntryVec;
} // namespace Pathfinding

namespace std
{
template <> void vector<Pathfinding::EdgeRef>::push_back(const Pathfinding::EdgeRef &);
template <> void vector<int>::resize(unsigned int, int);
} // namespace std
template __declspec(noinline) unsigned int std::vector<Pathfinding::EdgeRef>::size() const;
namespace Pathfinding
{
template <class T> __forceinline unsigned int ArraySize(const std::vector<T> &v)
{
    return Storage(v).first == 0 ? 0 : (unsigned int)(Storage(v).last - Storage(v).first);
}
template <class T> __forceinline T &ArrayAt(std::vector<T> &v, unsigned int i)
{
    if (!(i < ArraySize(v)))
        _invalid_parameter_noinfo();
    return Storage(v).first[i];
}
template <class T> __forceinline void ArrayPop(std::vector<T> &v)
{
    if (ArraySize(v) != 0)
        --Storage(v).last;
}
} // namespace Pathfinding
using namespace Pathfinding;

__declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction *abstraction, EntryVec *table,
                                            std::vector<unsigned char> *bytes, std::vector<unsigned int> *entranceWords)
{
    std::vector<EdgeRef> *entrances = reinterpret_cast<std::vector<EdgeRef> *>(entranceWords);
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i)
    {
        EdgeRef seed;
        seed.block = ArrayAt(*entrances, i).block;
        seed.entrance = ArrayAt(*entrances, i).entrance;
        pending.push_back(seed);

        while (!(ArraySize(pending) == 0))
        {
            int parent = ParentEntrance(table, bytes, pending.back().block, pending.back().entrance);
            unsigned block = ParentBlock(pending.back().block);
            if (parent != 255)
            {
                ArrayPop(pending);
                continue;
            }

            if ((int)block >= (Storage(counts).first == 0 ? 0 : Storage(counts).last - Storage(counts).first))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            ArrayPop(pending);

            while (!(ArraySize(component) == 0))
            {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance, block,
                                  counts[block] - 1);
                abstraction->Neighbours(component.back().block, component.back().entrance,
                                        (std::vector<unsigned int> *)&neighbours);
                ArrayPop(component);
                for (unsigned j = 0; j < neighbours.size(); ++j)
                {
                    if (ParentEntrance(table, bytes, ArrayAt(neighbours, j).block, ArrayAt(neighbours, j).entrance) !=
                        255)
                        continue;
                    if ((unsigned)ParentBlock(ArrayAt(neighbours, j).block) == block)
                        component.push_back(ArrayAt(neighbours, j));
                    else
                        pending.push_back(ArrayAt(neighbours, j));
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, (ECBase::ECDynArray<Block> *)table, bytes);
}
