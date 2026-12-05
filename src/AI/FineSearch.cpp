// The original translation unit of the object 0x00A53640..0x00A55820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/NodeWordTable.h"
#include "Pathfinding/FineSearch.h"
#include "Pathfinding/FineSearchBase.h"
#include "Pathfinding/SearchEnvironment.h"
#include "Pathfinding/Grid.h"
#include "EC/ITimer.h"
#include <vector>
#include <memory>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>

namespace
{
typedef Pathfinding::NodeWordTable StdLayoutClass0;

typedef char StdOffset0_words[offsetof(StdLayoutClass0, words) == 0x0 ? 1 : -1];

typedef char StdOffset0_blocks[offsetof(StdLayoutClass0, blocks) == 0xC ? 1 : -1];

typedef char StdOffset0_gridWidthWords[offsetof(StdLayoutClass0, gridWidthWords) == 0x1C ? 1 : -1];

typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];

} // namespace

using namespace Pathfinding;

void __cdecl _invalid_parameter_noinfo();

extern "C" void __cdecl _invalid_parameter_noinfo();

struct PathVectorAccess : std::vector<unsigned>
{
    using std::vector<unsigned>::_Myfirst;
    using std::vector<unsigned>::_Mylast;
    using std::vector<unsigned>::_Myend;
};

__forceinline unsigned pathSize(std::vector<unsigned> *path)
{
    return static_cast<PathVectorAccess *>(path)->_Myfirst == 0
               ? 0
               : static_cast<PathVectorAccess *>(path)->_Mylast - static_cast<PathVectorAccess *>(path)->_Myfirst;
}

__forceinline unsigned pathCapacity(std::vector<unsigned> *path)
{
    return static_cast<PathVectorAccess *>(path)->_Myfirst == 0
               ? 0
               : static_cast<PathVectorAccess *>(path)->_Myend - static_cast<PathVectorAccess *>(path)->_Myfirst;
}

__forceinline void appendPath(std::vector<unsigned> *path, unsigned &node)
{
    if (pathSize(path) < pathCapacity(path))
    {
        unsigned *p = static_cast<PathVectorAccess *>(path)->_Mylast;
        *p = node;
        static_cast<PathVectorAccess *>(path)->_Mylast = p + 1;
    }
    else
        path->insert(path->end(), node);
}

__forceinline void tracePath(FineSearch *self, unsigned &endNode, std::vector<unsigned> *outPath)
{
    unsigned node = endNode;
    unsigned *w = &self->NodeWordRef(node);
    unsigned dc = (*w >> 26) & 15;
    unsigned q = dc / 3;
    endNode = (((q * 3 - dc) + 1 + node) & 0xffff) + (1 - q) * 0x10000 + (node & 0xffff0000);
    for (;;)
    {
        if (endNode == outPath->back())
            break;
        outPath->push_back(endNode);
        if (self->NodeState(endNode) != 1)
            break;
        w = &self->NodeWordRef(endNode);
        dc = (*w >> 26) & 15;
        q = dc / 3;
        endNode = (endNode & 0xffff0000) + ((((q * 3 - dc) + 1 + endNode) & 0xffff) + (1 - q) * 0x10000);
    }
}

struct NodeRef
{
    unsigned *w;
    float G() const
    {
        return (float)(*w & 0x1fff) * 0.5;
    }
    void Set(unsigned g, unsigned dir)
    {
        *w = ((dir << 26) & 0x3c000000) | (g & 0x1fff) | (*w & 0xc3ffe000);
    }
};

namespace Pathfinding
{
// Preserve the checked iterator and volatile increment emitted by the original.
template <class T> struct VectorAccess : std::vector<T>
{

    struct iterator : std::_Iterator_base
    {
        T *position;
        iterator() : position(0)
        {
        }
        iterator(T *p, const std::_Container_base *owner)
        {
            if (!(owner && ((const VectorAccess *)owner)->_Myfirst <= p && p <= ((const VectorAccess *)owner)->_Mylast))
                _invalid_parameter_noinfo();
            _Mycont = owner;
            position = p;
        }
        T &operator*() const
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            return *position;
        }
        iterator &operator++()
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            ++static_cast<T *volatile &>(position);
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(_Mycont && _Mycont == other._Mycont))
                _invalid_parameter_noinfo();
            return position == other.position;
        }
        bool operator!=(const iterator &other) const
        {
            return !(*this == other);
        }
    };
    iterator begin()
    {
        return iterator(this->_Myfirst, (const std::_Container_base *)this);
    }
    iterator finish()
    {
        return iterator(this->_Mylast, (const std::_Container_base *)this);
    }
};

} // namespace Pathfinding

__forceinline unsigned clampCost(float cost)
{
    unsigned value = (unsigned)(cost * 2.0);
    if (value >= 4096)
        value = 4095;
    return value & 8191;
}

__forceinline unsigned pack(float g, float h)
{
    unsigned gq = clampCost(g);
    unsigned hq = clampCost(h);
    return ((hq | 0xfffe8000u) << 13) | (gq & 8191);
}

// From src/AI/0x00A53640_Pathfinding_NodeWordTable_SetGridWidth.cpp
// FUNCTION: 0x00A53640
void Pathfinding::NodeWordTable::SetGridWidth(int width)
{
    gridWidthWords = (unsigned int)(width + 0xf) >> 4;
}

// From src/AI/0x00A53650_Pathfinding_NodeWordTable_BlockIndex.cpp
// FUNCTION: 0x00A53650
int Pathfinding::NodeWordTable::BlockIndex(unsigned int node)
{
    return (int)(((node >> 4) & 0xfff) * gridWidthWords + (node >> 0x14));
}

// From src/AI/0x00A53670_Pathfinding_NodeWordTable_CellInBlock.cpp
// FUNCTION: 0x00A53670
int Pathfinding::NodeWordTable::CellInBlock(unsigned int node)
{
    return (int)(((node >> 0x10) & 0xf) + (node & 0xf) * 0x10);
}

// FUNCTION: 0x00A53690
unsigned int Pathfinding::FineSearch::HeapSize()
{
    return heapCount;
}

// From src/AI/0x00A536A0_Pathfinding_FineSearch_NodeF.cpp
// Evaluates f = g/2 + h/2 on a packed node word (ECX = const unsigned int *).
// FUNCTION: 0x00A536A0
namespace Pathfinding
{
__declspec(noinline) float __fastcall PackedNodeF(const unsigned int *packed)
{
    unsigned v = *packed;
    unsigned hi = (v >> 13) & 0x1fff;
    unsigned lo = v & 0x1fff;
    float a = (float)hi * 0.5;
    float b = (float)lo * 0.5;
    return a + b;
}
} // namespace Pathfinding

// From src/AI/0x00A53700_Pathfinding_FineSearch_HeapNodeWorse.cpp
// FUNCTION: 0x00A53700
__declspec(noinline) bool FineSearch::IsWorse::operator()(const unsigned int &a, const unsigned int &b) const
{
    float fVar1 = (float)(a & 0x1fff) * 0.5;
    float fVar2 = (float)(b & 0x1fff) * 0.5;
    float ha = (float)(a >> 13 & 0x1fff) * 0.5;
    float fVar5 = ha + fVar1;
    float hb = (float)(b >> 13 & 0x1fff) * 0.5;
    float fVar3 = hb + fVar2;
    if (fVar5 > fVar3 + 0.0010000000474974513)
        return true;
    fVar5 = PackedNodeF(&a);
    fVar3 = PackedNodeF(&b);
    if (!(fVar5 + 9.999999974752427e-07 < fVar3))
    {
        if (fVar5 - 9.999999974752427e-07 <= fVar3)
        {
            return fVar1 < fVar2 - 0.0010000000474974513;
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
    unk20 = 0;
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
    blocks.resize(blocks.size() < 10 ? blocks.size() : 10, std::vector<NodeWord>());
    unsigned int n = blocks.size();
    while (n > 0)
    {
        unsigned int len = blocks[n - 1].size();
        memset(&blocks[n - 1][0], 0, len * 4);
        --n;
    }
    unk20 = 0;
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
    if (unk20 < blocks.size())
    {
        unsigned int orig = node;
        node = BlockIndex(orig);
        words[node] = unk20;
        std::vector<NodeWord> &b = blocks[unk20];
        *out = b[CellInBlock(orig)].bits;
        ++unk20;
        return;
    }
    ++unk20;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero;
    memset(&zero, 0, sizeof zero);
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
    if (unk20 < blocks.size())
    {
        unsigned int orig = node;
        unsigned int u = ++unk20;
        node = BlockIndex(orig);
        words[node] = u - 1;
        std::vector<NodeWord> &b = blocks[unk20 - 1];
        return b[CellInBlock(orig)].bits;
    }
    ++unk20;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero;
    memset(&zero, 0, sizeof zero);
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
    if (unk20 < blocks.size())
    {
        ++unk20;
        words[BlockIndex(node)] = unk20 - 1;
        unsigned v = *value;
        blocks[unk20 - 1][CellInBlock(node)].bits = v;
        return;
    }
    ++unk20;
    {
        unsigned key = BlockIndex(node);
        words[key] = blocks.size();
    }
    unsigned n = blocks.size();
    blocks.resize(n + 1);
    std::vector<NodeWord> &newBlock = blocks[blocks.size() - 1];
    NodeWord zero;
    memset(&zero, 0, sizeof zero);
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
    heap.erase(heap.begin(), heap.end());
    this->pops = 0;
    this->heapCount = 0;
}

// FUNCTION: 0x00A54B30
int Pathfinding::FineSearch::NodeState(unsigned int node)
{
    unsigned int v = 0;
    this->ReadNodeWord(node, &v);
    unsigned char sign = (unsigned char)(v >> 31);
    if ((sign & 1) == 0)
    {
        return 2;
    }
    unsigned char c = (unsigned char)(v >> 30);
    int r = (unsigned char)~c;
    if (r & 1)
    {
        return 1;
    }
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
    tracePath(this, endNode, outPath);
    unsigned idx = 0;
    for (; idx < outPath->size(); ++idx)
    {
        if (environment->IsDoorCell((*outPath)[idx]))
        {
            endNode = (*outPath)[idx];
            if (endNode != 0xffffffff)
            {
                outPath->erase(outPath->begin(), outPath->end());
                appendPath(outPath, endNode);
            }
            break;
        }
    }
}

// From src/AI/0x00A55160_Pathfinding_FineSearch_HeapPop.cpp
// FUNCTION: 0x00A55160
void Pathfinding::FineSearch::HeapPop()
{
    heapCount = heapCount - 1;
    pops = pops + 1;
    unsigned *w = &NodeWordRef(heap[0]);
    *w = *w & 0xbfffffff;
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
    std::vector<unsigned int> *v = &heap;
    v->push_back(node);
    int n = (int)v->size();
    HeapSiftUp(n - 1);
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
    unsigned n = node;
    FineSearch *self = this;
    unsigned *parentW = &self->NodeWordRef(parent);
    unsigned *w = &self->NodeWordRef(n);
    float h = cost->Cost(n, goal, goal);
    unsigned code = ((((n >> 16) - (parent >> 16)) * 3 - (parent & 0xffff)) + 4 + n) << 26;
    *w = (*w & 0xc3ffffff) | (code & 0x3c000000);
    float turn;
    unsigned pc = ((*parentW >> 26) & 0xf);
    unsigned nc = ((*w >> 26) & 0xf);
    unsigned bend = nc;
    if (pc == nc)
        bend = 0;
    else if (!pc)
        bend = pc;
    turn = bend == 0 ? 0.0f : 1.0f;
    unsigned gp = *parentW & 0x1fff;
    float gh = (float)gp * 0.5f;
    float c = cost->Cost(parent, n, goal);
    float g = c + gh + turn;
    unsigned gq = (unsigned)(g * 2.0f);
    if (gq >= 0x1000)
    {
        gq = 0xfff;
    }
    *w = (*w & 0xffffe000) | (gq & 0x1fff);
    unsigned hq = (unsigned)(h * 2.0f);
    if (hq >= 0x1000)
    {
        hq = 0xfff;
    }
    *w = ((hq & 0x1fff) | 0xfffe0000) << 13 | (*w & 0xfc001fff);
    self->HeapPush(n, w);
    if (h < self->keptH)
    {
        self->keptNode = n;
        self->keptH = h;
    }
}

// FUNCTION: 0x00A55480
void Pathfinding::FineSearch::RelaxOpenNode(unsigned p1, unsigned p2, SearchEnvironment *env, unsigned p4)
{
    NodeRef a;
    a.w = &NodeWordRef(p1);
    NodeRef b;
    b.w = &NodeWordRef(p2);
    float half = a.G();
    float fVar1 = half + env->Cost(p1, p2, p4);
    float bhalf = b.G();
    if (bhalf > fVar1)
    {
        unsigned uVar3 = (unsigned)(fVar1 + fVar1);
        if (uVar3 >= 0x1000)
        {
            uVar3 = 0xfff;
        }
        b.Set(uVar3, (((p2 >> 0x10) - (p1 >> 0x10)) * 3 - (p1 & 0xffff)) + 4 + p2);
        SiftUpNode(p2);
    }
}

// NONMATCHING: 9 bytes differ; exact size 609 bytes; VC8 places spilled current in [esp+0x24] and end in [esp+0x20] instead of [esp+0x38]/[esp+0x24] because &width is address-taken in the same TU as WriteNodeWord (0x00A547F0)
// FUNCTION: 0x00A555B0
bool FineSearch::Search(SearchEnvironment *environment, unsigned start, unsigned goal, std::vector<unsigned> *outPath,
                        EC::ITimer *timer, float timeLimit, int width)
{
    typedef double(__thiscall * TimerUpdate)(EC::ITimer *, float);
    ((TimerUpdate)(*(void ***)timer)[1])(timer, 0.0f);
    bool keepGoing = true;
    Clear();
    SetGridWidth(width);
    unsigned g = goal;
    unsigned st = start;
    keptNode = st;
    float h = environment->Cost(st, g, g);
    keptH = h;
    width = pack(0.0f, h);
    expansions = 0;
    ((VectorAccess<unsigned> *)outPath)->resize(0, 0);
    HeapPush(st, (unsigned *)&width);

    unsigned current;
    while (keepGoing)
    {
        current = HeapFront();
        HeapPop();
        ++expansions;
        if (current == goal)
            goto found;
        ((VectorAccess<unsigned> *)&successors)->resize(0, 0);
        environment->GetSuccessors(current, &successors);
        VectorAccess<unsigned>::iterator it;
        for (it = ((VectorAccess<unsigned> *)&successors)->begin();
             it != ((VectorAccess<unsigned> *)&successors)->finish(); ++it)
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
