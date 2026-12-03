#include "Pathfinding/FineSearch.h"
#include <vector>
#include "Pathfinding/NodeWordTable.h"
#include "Pathfinding/FineSearchBase.h"
#include <memory>
#include <string.h>
#include <Pathfinding/SearchEnvironment.h>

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

// From src/AI/0x00A536A0_Pathfinding_FineSearch_NodeF.cpp
// FUNCTION: 0x00A536A0
float FineSearch::NodeF()
{
    unsigned v = *(unsigned *)this;
    unsigned hi = (v >> 13) & 0x1fff;
    unsigned lo = v & 0x1fff;
    float a = (float)hi * 0.5;
    float b = (float)lo * 0.5;
    return a + b;
}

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
    fVar5 = ((FineSearch *)&a)->NodeF();
    fVar3 = ((FineSearch *)&b)->NodeF();
    if (!(fVar5 + 9.999999974752427e-07 < fVar3))
    {
        if (fVar5 - 9.999999974752427e-07 <= fVar3)
        {
            return fVar1 < fVar2 - 0.0010000000474974513;
        }
    }
    return false;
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

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
unsigned int Pathfinding::FineSearch::HeapSize()
{
    return heapCount;
}
