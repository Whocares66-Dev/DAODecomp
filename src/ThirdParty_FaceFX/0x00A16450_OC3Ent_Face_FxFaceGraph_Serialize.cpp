#include <new>
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{

class FxArchive
{
  public:
    int unk0;
    int mode;
    unsigned short FUN_00A0F520(const char *name, unsigned int update,
                                unsigned short value); // 0x00A0F520
    FxArchive *FUN_00A0E350(unsigned int *value);      // 0x00A0E350
    __forceinline bool IsLoading() const
    {
        return mode == 0 || mode == 1;
    }
    __forceinline bool IsSaving() const
    {
        return mode == 4 || mode == 2 || mode == 3;
    }
};

struct FxArrayStorage4
{
    void *data;
    unsigned int capacity;
    unsigned int count;

    __forceinline FxArrayStorage4() : data(0), capacity(0), count(0)
    {
    }
    __forceinline ~FxArrayStorage4()
    {
        FxFree(data, capacity * 4);
        data = 0;
        count = 0;
        capacity = 0;
    }
    __forceinline void Clear()
    {
        FxArrayStorage4 empty;
        FxSwap(data, empty.data);
        FxSwap(capacity, empty.capacity);
        FxSwap(count, empty.count);
    }
    void FUN_00A10B20(unsigned int n); // 0x00A10B20
    void *FUN_00A156C0(const FxArrayStorage4 *src);
};

struct NodeGroupLocal
{
    int value;
    FxArrayStorage4 part;
    __forceinline explicit NodeGroupLocal(unsigned int n = 0) : value(0)
    {
        if (n)
        {
            part.data = FxAlloc(n * 4);
            part.capacity = n;
        }
    }
    __forceinline NodeGroupLocal(const NodeGroupLocal &o) : value(o.value)
    {
        part.FUN_00A156C0(&o.part);
    }
    __forceinline ~NodeGroupLocal()
    {
    }
};

void FUN_00A15800(NodeGroupLocal *, const NodeGroupLocal *);
void FUN_00A15960(int, int);

struct NodeGroupBuffer
{
    NodeGroupLocal *data;
    unsigned int capacity;
    unsigned int count;
    __forceinline ~NodeGroupBuffer()
    {
        FUN_00A15960((int)data, (int)(data + count));
        FxFree(data, capacity * 16);
    }
};

struct NodeGroupArray
{
    NodeGroupLocal *data;
    unsigned int capacity;
    unsigned int count;
    void FUN_00A15B00(unsigned int n);
    void FUN_00A15BF0(const NodeGroupLocal *item);
    __forceinline NodeGroupLocal &Back()
    {
        return data[count - 1];
    }
};

__declspec(noinline) void *FxArrayStorage4::FUN_00A156C0(const FxArrayStorage4 *src)
{
    unsigned int n = src->count;
    void *p = (n == 0) ? 0 : FxAlloc(n * 4);
    data = p;
    capacity = n;
    count = 0;
    while (count < src->count)
    {
        unsigned int *dst = (unsigned int *)data + count;
        if (dst)
            *dst = ((unsigned int *)src->data)[count];
        ++count;
    }
    return this;
}

__declspec(noinline) void FUN_00A15800(NodeGroupLocal *dst, const NodeGroupLocal *src)
{
    new (dst) NodeGroupLocal(*src);
}

__declspec(noinline) void NodeGroupArray::FUN_00A15BF0(const NodeGroupLocal *item)
{
    if (count >= capacity)
    {
        unsigned int n;
        if (capacity == 0)
            n = 1;
        else
        {
            n = capacity * 2;
            if (!n)
                goto zero;
        }
        NodeGroupLocal *p = (NodeGroupLocal *)FxAlloc(n * 16);
        goto ready;
    zero:
        p = 0;
    ready:
        NodeGroupBuffer b = {p, n, 0};
        while (b.count < count)
        {
            const NodeGroupLocal &src = data[b.count];
            NodeGroupLocal *dst = p + b.count;
            new (dst) NodeGroupLocal(src);
            ++b.count;
        }
        FUN_00A15800(p + b.count, item);
        ++b.count;
        FxSwap(data, b.data);
        FxSwap(capacity, b.capacity);
        FxSwap(count, b.count);
    }
    else
    {
        FUN_00A15800(data + count, item);
        ++count;
    }
}

struct NodePtrArray
{
    FxFaceGraphNode **data;
    unsigned int capacity;
    unsigned int count;
    void FUN_00A159B0(FxArchive *archive); // 0x00A159B0
};

// FUNCTION: 0x00A16450
void FxFaceGraph::Serialize(FxArchive &arc)
{
    if (arc.IsLoading())
    {
        FUN_00A163A0();
    }

    FxObject::Serialize(arc);
    unsigned short version = arc.FUN_00A0F520("FxFaceGraph", 0, 0);
    reinterpret_cast<NodePtrArray &>(nodes).FUN_00A159B0(&arc);

    if (arc.IsLoading())
    {
        unsigned int numNodes = nodes.count;
        if (numNodes > 0)
        {
            hash = new FxFaceGraphNodeHash();
        }
        for (unsigned int i = 0; i < numNodes; ++i)
        {
            FxFaceGraphNode *&node = nodes.data[i];
            FxFaceGraphNode *n = node;
            hash->FUN_00A16010(reinterpret_cast<FxName &>(n->name).GetAsString().c_str(), &node);
        }
    }

    if (version >= 1)
    {
        unsigned int count = entries.count;
        unsigned int elementCount;
        arc.FUN_00A0E350(&count);
        if (arc.IsSaving())
        {
            for (unsigned int i = 0; i < count; ++i)
            {
                FxFaceGraphNodeGroup &group = entries.data[i];
                unsigned int x = group.nodes.count;
                arc.FUN_00A0E350(&x);
            }
        }
        else if (arc.IsLoading())
        {
            NodeGroupArray &groups = reinterpret_cast<NodeGroupArray &>(entries);
            groups.FUN_00A15B00(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                elementCount = 0;
                arc.FUN_00A0E350(&elementCount);
                groups.FUN_00A15BF0(&NodeGroupLocal());
                unsigned int num = elementCount;
                NodeGroupLocal &back = groups.Back();
                back.part.Clear();
                back.part.FUN_00A10B20(num);
            }
        }
    }

    if (arc.IsLoading())
    {
        FUN_00A15860(version < 1);
        FUN_00A161B0(version < 1);
    }
}

} // namespace Face
} // namespace OC3Ent
