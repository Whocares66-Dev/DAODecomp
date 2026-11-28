#include <new>

namespace OC3Ent
{
namespace Face
{
void __cdecl FxFree(void *, unsigned);
void *__cdecl FxAlloc(unsigned);
class FxClass;
struct FxFaceGraphNode
{
    virtual const FxClass *GetClass() const;
};
struct Payload
{
    FxFaceGraphNode **data;
    unsigned capacity;
    unsigned count;
    Payload() : data(0), capacity(0), count(0)
    {
    }
    Payload(const Payload &other) : capacity(other.count), count(0)
    {
        data = capacity ? (FxFaceGraphNode **)OC3Ent::Face::FxAlloc(capacity * 4) : 0;
        for (; count < other.count; ++count)
            data[count] = other.data[count];
    }
    ~Payload()
    {
        OC3Ent::Face::FxFree(data, capacity * 4);
        data = 0;
        count = 0;
        capacity = 0;
    }
};
struct Entry
{
    const FxClass *value;
    Payload payload;
    __forceinline Entry(const FxClass *p) : value(p)
    {
        if (payload.count)
            payload.data = (FxFaceGraphNode **)OC3Ent::Face::FxAlloc(payload.count * 4);
    }
    ~Entry()
    {
    }
};
struct Array
{
    Entry *entries;
    unsigned unk4;
    unsigned count;
    void FUN_00A15BF0(const Entry &);
    __forceinline unsigned Find(const FxClass *value)
    {
        if (value)
        {
            unsigned n = count;
            for (unsigned i = 0; i < n; ++i)
                if (entries[i].value == value)
                    return i;
        }
        return -1;
    }
};
__declspec(noinline) void Array::FUN_00A15BF0(const Entry &value)
{
    if (count >= unk4)
    {
        unsigned capacity = unk4 ? 2 * unk4 : 1;
        Entry *fresh = capacity ? (Entry *)OC3Ent::Face::FxAlloc(capacity * sizeof(Entry)) : 0;
        unsigned n = 0;
        for (; n < count; ++n)
            new (fresh + n) Entry(entries[n]);
        new (fresh + n) Entry(value);
        Entry *old = entries;
        unsigned oldCapacity = unk4;
        unsigned oldCount = count;
        entries = fresh;
        unk4 = capacity;
        count = n + 1;
        for (unsigned i = 0; i < oldCount; ++i)
            old[i].~Entry();
        OC3Ent::Face::FxFree(old, oldCapacity * sizeof(Entry));
    }
    else
    {
        new (entries + count) Entry(value);
        ++count;
    }
}
struct FxFaceGraph
{
    char pad[0x14];
    Entry *entries;
    unsigned unk18;
    unsigned count;
    __forceinline unsigned Find(const FxClass *value)
    {
        if (value)
        {
            unsigned n = count;
            for (unsigned i = 0; i < n; ++i)
                if (entries[i].value == value)
                    return i;
        }
        return -1;
    }
    void RegisterNodeType(FxFaceGraphNode *);
};
// Registers a graph node's runtime class, reusing an empty type entry when
// possible.
// FUNCTION: 0x00A15F20
void FxFaceGraph::RegisterNodeType(FxFaceGraphNode *obj)
{
    const FxClass *value = obj->GetClass();
    if (Find(value) != (unsigned)-1)
        return;
    unsigned n = count;
    Entry *p;
    for (unsigned i = 0; i < n; ++i)
    {
        p = entries + i;
        if (!p->value)
        {
            p->value = value;
            return;
        }
    }
    ((Array *)&entries)->FUN_00A15BF0(Entry(obj->GetClass()));
}

} // namespace Face
} // namespace OC3Ent
