extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)
#include <windows.h>
struct GMemory
{
    static void __stdcall Free(void *);
};
struct RCNode
{
    unsigned unk0;
    int unk4;
    volatile LONG refCount;
    unsigned char text[1];
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
    __forceinline RCPtr(const RCPtr &r) throw() : p(r.p)
    {
        InterlockedExchangeAdd(&p->refCount, 1);
    }
    __forceinline ~RCPtr() throw()
    {
        if (InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct Pair
{
    int a, b;
};
struct Input
{
    RCPtr *key;
    Pair *value;
};
struct Payload
{
    RCPtr key;
    Pair value;
    __forceinline Payload(const Input &in) throw() : key(*in.key), value(*in.value)
    {
    }
    __forceinline void AssignInput(Input *);
};
__forceinline void Payload::AssignInput(Input *in)
{
    key.Assign(*in->key);
    value = *in->value;
}
struct FUN_009BB110_Context
{
    int unk0;
    RCPtr key;
    Pair value;
    __forceinline FUN_009BB110_Context(const Payload &v) throw() : unk0(-1), key(v.key), value(v.value)
    {
    }
    FUN_009BB110_Context *FUN_009BB110(const FUN_009BB110_Context *);
};
struct TableData
{
    unsigned count, mask;
    FUN_009BB110_Context entries[1];
};
struct Table
{
    TableData *data;
    void FUN_009BBA90(Input *, unsigned);
    void FUN_009BB290(unsigned);
};
void __fastcall FUN_009BB290(TableData **, void *, unsigned);
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(RCNode *r)
{
    HashInput result;
    result.length = r->unk0 & 0x7fffffff;
    result.text = r->text;
    return result;
}
// Inserts an entry into a ref-counted hash table.
// FUNCTION: 0x009BBA90
void Table::FUN_009BBA90(Input *input, unsigned hash)
{
    volatile unsigned initialized = 0;
    if (!data)
        FUN_009BB290(8);
    else if (data->count * 5 > data->mask * 4 + 4)
        FUN_009BB290(data->mask * 2 + 2);
    TableData *header = data;
    unsigned index = (volatile unsigned &)hash;
    index &= header->mask;
    _WriteBarrier();
    ++header->count;
    FUN_009BB110_Context *entry = &data->entries[index];
    if (entry->unk0 == -2)
    {
        Payload temp(*input);
        entry->FUN_009BB110_Context::FUN_009BB110_Context(temp);
    }
    else
    {
        hash = index;
        unsigned mask = data->mask;
        do
        {
            hash = (hash + 1) & mask;
        } while (data->entries[hash].unk0 != -2);
        FUN_009BB110_Context *vacant = &data->entries[hash];
        Payload *payload = (Payload *)&entry->key;
        RCPtr *key = &payload->key;
        RCNode *node = key->p;
        HashInput hi = GetInput(node);
        unsigned original = FUN_0090F100(hi.text, hi.length, 0x1505) & mask;
        if (original == index)
        {
            if (vacant)
                vacant->FUN_009BB110(entry);
            payload->AssignInput(input);
            entry->unk0 = hash;
        }
        else
        {
            unsigned otherMask = data->mask;
            node = key->p;
            hi = GetInput(node);
            original = FUN_0090F100(hi.text, hi.length, 0x1505) & otherMask;
            FUN_009BB110_Context *prev = &data->entries[original];
            while (prev->unk0 != index)
                prev = &data->entries[prev->unk0];
            if (vacant)
                vacant->FUN_009BB110(entry);
            prev->unk0 = hash;
            payload->AssignInput(input);
            entry->unk0 = -1;
        }
    }
}
