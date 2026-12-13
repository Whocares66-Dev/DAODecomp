// The original translation unit of the object 0x00A53640..0x00A55820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/NodeWordTable.h"
#include "Pathfinding/FineSearch.h"
#include "Pathfinding/FineSearchBase.h"
#include "Pathfinding/SearchEnvironment.h"
#include "Pathfinding/Grid.h"
#include "Math/Vector3f.h"
#include "EC/ITimer.h"
#include <stddef.h>

using namespace Pathfinding;

// A search word stores g and h in half steps (13 bits each), then a four-bit
// predecessor direction, the open bit and the visited bit.
struct NodeRef
{
    unsigned *word;
    float G() const
    {
        return (*word & 0x1fff) * 0.5f;
    }
    void Set(unsigned g, unsigned dir)
    {
        *word = ((dir << 26) & 0x3c000000) | (g & 0x1fff) | (*word & 0xc3ffe000);
    }
};

// Each step uses the index in a 3-by-3 neighbourhood, with 4 at the centre.
// Both writers keep only the low four bits.
static inline unsigned StepDirection(unsigned parent, unsigned node)
{
    return ((node >> 16) - (parent >> 16)) * 3 - (parent & 0xffff) + 4 + node;
}

static inline unsigned PackCost(float cost)
{
    unsigned value = static_cast<unsigned>(cost * 2.0f);
    if (value >= 4096)
        value = 4095;
    return value & 0x1fff;
}

// From src/AI/0x00A53640_Pathfinding_NodeWordTable_SetGridWidth.cpp
// FUNCTION: 0x00A53640
void Pathfinding::NodeWordTable::SetGridWidth(int width)
{
    gridWidthWords = (width + 15u) >> 4;
}

// From src/AI/0x00A53650_Pathfinding_NodeWordTable_BlockIndex.cpp
// FUNCTION: 0x00A53650
int Pathfinding::NodeWordTable::BlockIndex(unsigned int node)
{
    return ((node >> 4) & 0xfff) * gridWidthWords + (node >> 20);
}

// From src/AI/0x00A53670_Pathfinding_NodeWordTable_CellInBlock.cpp
// FUNCTION: 0x00A53670
int Pathfinding::NodeWordTable::CellInBlock(unsigned int node)
{
    return ((node >> 16) & 0xf) + (node & 0xf) * 16;
}

// FUNCTION: 0x00A53690
unsigned int Pathfinding::FineSearch::HeapSize()
{
    return heapCount;
}

namespace Pathfinding
{
// From src/AI/0x00A536A0_Pathfinding_FineSearch_NodeF.cpp
// Evaluates f = g/2 + h/2 on a packed node word (ECX = const unsigned int *).
// FUNCTION: 0x00A536A0
float __fastcall PackedNodeF(const unsigned int *packed)
{
    unsigned v = *packed;
    unsigned hi = (v >> 13) & 0x1fff;
    unsigned lo = v & 0x1fff;
    float h = hi * 0.5f;
    float g = lo * 0.5f;
    return h + g;
}
} // namespace Pathfinding

// From src/AI/0x00A53700_Pathfinding_FineSearch_HeapNodeWorse.cpp
// FUNCTION: 0x00A53700
bool FineSearch::IsWorse::operator()(const unsigned int &a, const unsigned int &b) const
{
    float ga = (a & 0x1fff) * 0.5f;
    float gb = (b & 0x1fff) * 0.5f;
    float ha = (a >> 13 & 0x1fff) * 0.5f;
    float fa = ha + ga;
    float hb = (b >> 13 & 0x1fff) * 0.5f;
    float fb = hb + gb;
    if (fa > fb + 0.001f)
        return true;
    fa = PackedNodeF(&a);
    fb = PackedNodeF(&b);
    if (!(fa + 0.000001f < fb))
    {
        if (fa - 0.000001f <= fb)
        {
            return ga < gb - 0.001f;
        }
    }
    return false;
}

// FUNCTION: 0x00A53850
int Pathfinding::FineSearch::HeapFront()
{
    return heap[0];
}

// From src/AI/0x00A53F90_Pathfinding_NodeWordTable_NodeWordTable.cpp
// FUNCTION: 0x00A53F90
Pathfinding::NodeWordTable::NodeWordTable()
{
    gridWidthWords = 0;
    nextFreeBlock = 0;
}

// From src/AI/0x00A540F0_Pathfinding_NodeWordTable_NodeWordTable.cpp
// FUNCTION: 0x00A540F0
Pathfinding::NodeWordTable::~NodeWordTable()
{
    blocks.resize(0);
}

// From src/AI/0x00A541C0_Pathfinding_NodeWordTable_Clear.cpp
// FUNCTION: 0x00A541C0
void Pathfinding::NodeWordTable::Clear()
{
    words.clear();
    blocks.resize(blocks.size() < 10 ? blocks.size() : 10);
    unsigned int n = blocks.size();
    while (n > 0)
    {
        unsigned int len = blocks[n - 1].size();
        memset(&blocks[n - 1][0], 0, len * sizeof(NodeWord));
        --n;
    }
    nextFreeBlock = 0;
}

// From src/AI/0x00A54320_Pathfinding_NodeWordTable_ReadNodeWord.cpp
// FUNCTION: 0x00A54320
void Pathfinding::NodeWordTable::ReadNodeWord(unsigned int node, unsigned int *out)
{
    unsigned int key = BlockIndex(node);
    std::map<unsigned int, int>::iterator it = words.find(key);
    if (it != words.end())
    {
        std::vector<NodeWord> &b = blocks[it->second];
        *out = b[CellInBlock(node)].bits;
        return;
    }
    if (nextFreeBlock < blocks.size())
    {
        unsigned int orig = node;
        node = BlockIndex(orig);
        words[node] = nextFreeBlock;
        std::vector<NodeWord> &b = blocks[nextFreeBlock];
        *out = b[CellInBlock(orig)].bits;
        ++nextFreeBlock;
        return;
    }
    ++nextFreeBlock;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero = {0};
    newBlock.resize(0x100, zero);
    std::vector<NodeWord> &b = blocks[blocks.size() - 1];
    *out = b[CellInBlock(node)].bits;
}

// From src/AI/0x00A54590_Pathfinding_NodeWordTable_NodeWordRef.cpp
// FUNCTION: 0x00A54590
unsigned int &Pathfinding::NodeWordTable::NodeWordRef(unsigned int node)
{
    unsigned int key = BlockIndex(node);
    std::map<unsigned int, int>::iterator it = words.find(key);
    if (it != words.end())
    {
        std::vector<NodeWord> &b = blocks[it->second];
        return b[CellInBlock(node)].bits;
    }
    if (nextFreeBlock < blocks.size())
    {
        unsigned int orig = node;
        unsigned int u = ++nextFreeBlock;
        node = BlockIndex(orig);
        words[node] = u - 1;
        std::vector<NodeWord> &b = blocks[nextFreeBlock - 1];
        return b[CellInBlock(orig)].bits;
    }
    ++nextFreeBlock;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero = {0};
    newBlock.resize(0x100, zero);
    std::vector<NodeWord> &b = blocks[blocks.size() - 1];
    return b[CellInBlock(node)].bits;
}

// From src/AI/0x00A547F0_Pathfinding_NodeWordTable_WriteNodeWord.cpp
// FUNCTION: 0x00A547F0
void Pathfinding::NodeWordTable::WriteNodeWord(unsigned node, unsigned *value)
{
    unsigned v;
    std::map<unsigned, int>::iterator it = words.find(BlockIndex(node));
    if (it != words.end())
    {
        v = *value;
        blocks[it->second][CellInBlock(node)].bits = v;
        return;
    }
    if (nextFreeBlock < blocks.size())
    {
        ++nextFreeBlock;
        words[BlockIndex(node)] = nextFreeBlock - 1;
        unsigned v = *value;
        blocks[nextFreeBlock - 1][CellInBlock(node)].bits = v;
        return;
    }
    ++nextFreeBlock;
    {
        unsigned key = BlockIndex(node);
        words[key] = blocks.size();
    }
    unsigned n = blocks.size();
    blocks.resize(n + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero = {0};
    newBlock.resize(256, zero);
    v = *value;
    blocks[blocks.size() - 1][CellInBlock(node)].bits = v;
}

// FUNCTION: 0x00A54A60
Pathfinding::FineSearchBase::FineSearchBase()
{
    pops = 0;
    heapCount = 0;
}

// FUNCTION: 0x00A54AB0
Pathfinding::FineSearchBase::~FineSearchBase()
{
}

// FUNCTION: 0x00A54AE0
void Pathfinding::FineSearchBase::Clear()
{
    NodeWordTable::Clear();
    heap.clear();
    this->pops = 0;
    this->heapCount = 0;
}

// FUNCTION: 0x00A54B30
int Pathfinding::FineSearch::NodeState(unsigned int node)
{
    unsigned int v = 0;
    this->ReadNodeWord(node, &v);
    unsigned char visited = v >> 31;
    if (!(visited & 1))
        return 2;
    unsigned char open = v >> 30;
    int closed = static_cast<unsigned char>(~open);
    if (closed & 1)
        return 1;
    return 0;
}

// FUNCTION: 0x00A54B70
unsigned int &Pathfinding::NodeWordTable::WordAt(unsigned int node)
{
    return NodeWordRef(node);
}

// From src/AI/0x00A54B80_Pathfinding_FineSearch_HeapSiftUp.cpp
// FUNCTION: 0x00A54B80
void FineSearch::HeapSiftUp(unsigned int index)
{
    IsWorse worse;
    while (index != 0)
    {
        unsigned int parent = (index - 1) >> 1;
        if (!worse(NodeWordRef(heap[parent]), NodeWordRef(heap[index])))
            break;

        unsigned int childNode = heap[index];
        heap[index] = heap[parent];
        heap[parent] = childNode;
        index = parent;
    }
}

// From src/AI/0x00A54CD0_Pathfinding_FineSearch_HeapSiftDown.cpp
// FUNCTION: 0x00A54CD0
void FineSearch::HeapSiftDown(unsigned index)
{
    IsWorse worse;
    unsigned left = 2 * index + 1;
    unsigned right = 2 * index + 2;
    if (left >= heap.size())
        return;
    unsigned child;
    if (right >= heap.size())
        child = left;
    else
        child = worse(NodeWordRef(heap[left]), NodeWordRef(heap[right])) ? right : left;
    if (worse(NodeWordRef(heap[index]), NodeWordRef(heap[child])))
    {
        unsigned saved = heap[index];
        heap[index] = heap[child];
        heap[child] = saved;
        HeapSiftDown(child);
    }
}

// FUNCTION: 0x00A54EA0
Pathfinding::FineSearch::FineSearch() : Pathfinding::FineSearchBase()
{
}

// FUNCTION: 0x00A54EF0
void FineSearch::BuildPath(SearchEnvironment *environment, unsigned endNode, std::vector<unsigned> *outPath)
{
    outPath->push_back(endNode);
    {
        unsigned node = endNode;
        unsigned *word = &WordAt(node);
        unsigned direction = (*word >> 26) & 15;
        unsigned directionRow = direction / 3;
        endNode =
            (((directionRow * 3 - direction) + 1 + node) & 0xffff) + (1 - directionRow) * 0x10000 + (node & 0xffff0000);
        for (;;)
        {
            if (endNode == outPath->back())
                break;
            outPath->push_back(endNode);
            if (NodeState(endNode) != 1)
                break;
            word = &WordAt(endNode);
            direction = (*word >> 26) & 15;
            directionRow = direction / 3;
            endNode = (endNode & 0xffff0000) +
                      ((((directionRow * 3 - direction) + 1 + endNode) & 0xffff) + (1 - directionRow) * 0x10000);
        }
    }
    for (unsigned i = 0; i < outPath->size(); ++i)
    {
        if (!environment->IsDoorCell((*outPath)[i]))
            continue;
        // VC8 expands the final push_back inside this early-exit block.
        do
        {
            endNode = (*outPath)[i];
            if (endNode == ~0u)
                break;
            outPath->clear();
            outPath->push_back(endNode);
        } while (false);
        return;
    }
}

// From src/AI/0x00A55160_Pathfinding_FineSearch_HeapPop.cpp
// FUNCTION: 0x00A55160
void Pathfinding::FineSearch::HeapPop()
{
    --heapCount;
    ++pops;
    NodeWordRef(heap[0]) &= 0xbfffffff;
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty())
    {
        HeapSiftDown(0);
    }
}

// FUNCTION: 0x00A55220
void FineSearch::HeapPush(unsigned int node, unsigned int *value)
{
    heapCount++;
    WriteNodeWord(node, value);
    heap.push_back(node);
    HeapSiftUp(heap.size() - 1);
}

// FUNCTION: 0x00A55280
void Pathfinding::FineSearch::SiftUpNode(unsigned node)
{
    for (unsigned index = 0; index < heap.size(); ++index)
    {
        if (heap[index] == node)
        {
            HeapSiftUp(index);
            return;
        }
    }
}

// FUNCTION: 0x00A552E0
void Pathfinding::FineSearch::PushOpenNode(unsigned parent, unsigned node, SearchEnvironment *cost, unsigned goal)
{
    unsigned *parentWord = &WordAt(parent);
    unsigned *word = &WordAt(node);
    float h = cost->Cost(node, goal, goal);
    unsigned code = StepDirection(parent, node) << 26;
    *word = (*word & 0xc3ffffff) | (code & 0x3c000000);
    unsigned parentDirection = (*parentWord >> 26) & 0xf;
    unsigned direction = (*word >> 26) & 0xf;
    unsigned bend = direction;
    if (parentDirection == direction)
        bend = 0;
    else if (!parentDirection)
        bend = parentDirection;
    float turn = bend == 0 ? 0.0f : 1.0f;
    unsigned packedParentCost = *parentWord & 0x1fff;
    float parentCost = packedParentCost * 0.5f;
    float step = cost->Cost(parent, node, goal);
    float g = step + parentCost + turn;
    unsigned packedG = PackCost(g);
    *word = (*word & 0xffffe000) | (packedG & 0x1fff);
    unsigned packedH = PackCost(h);
    *word = 0xc0000000u | ((packedH & 0x1fff) << 13) | (*word & 0xfc001fff);
    HeapPush(node, word);
    if (h < keptH)
    {
        keptNode = node;
        keptH = h;
    }
}

// FUNCTION: 0x00A55480
void Pathfinding::FineSearch::RelaxOpenNode(unsigned parent, unsigned node, SearchEnvironment *environment,
                                            unsigned goal)
{
    NodeRef from = {&WordAt(parent)};
    NodeRef to = {&WordAt(node)};
    float candidate = from.G() + environment->Cost(parent, node, goal);
    if (to.G() > candidate)
    {
        unsigned cost = PackCost(candidate);
        to.Set(cost, StepDirection(parent, node));
        SiftUpNode(node);
    }
}

// FUNCTION: 0x00A555B0
bool FineSearch::Search(SearchEnvironment *environment, unsigned start, unsigned goal, std::vector<unsigned> *outPath,
                        EC::ITimer *timer, float timeLimit, int width)
{
    timer->Update(0.0f);
    bool keepGoing = true;
    Clear();
    SetGridWidth(width);
    keptNode = start;
    float h = environment->Cost(start, goal, goal);
    keptH = h;
    unsigned packedG = PackCost(0.0f);
    unsigned packedH = PackCost(h);
    // Start open and visited, with direction 4 pointing back to this same node.
    unsigned int initialCost = 0xd0000000u | (packedH << 13) | (packedG & 0x1fff);
    expansions = 0;
    outPath->resize(0, 0);
    HeapPush(start, &initialCost);

    unsigned current;
    while (keepGoing)
    {
        current = HeapFront();
        HeapPop();
        ++expansions;
        if (current == goal)
            goto found;
        successors.resize(0, 0);
        environment->GetSuccessors(current, &successors);
        std::vector<unsigned>::iterator it;
        for (it = successors.begin(); it != successors.end(); ++it)
        {
            unsigned node = *it;
            int state = NodeState(node);
            switch (state)
            {
            case 0:
                RelaxOpenNode(current, node, environment, goal);
                break;
            case 2:
                PushOpenNode(current, node, environment, goal);
                break;
            }
            if (timer->SinceUpdate() > timeLimit)
            {
                keepGoing = false;
                break;
            }
        }
        if (HeapSize() <= 0)
            break;
    }
    keepGoing = false;
    BuildPath(environment, keptNode, outPath);
    goto cleanup;
found:
    BuildPath(environment, current, outPath);
cleanup:
    Clear();
    return keepGoing;
}
