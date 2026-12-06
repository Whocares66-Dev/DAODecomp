// The original translation unit of the object 0x00A32240..0x00A32B50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "NameRegistry.h"
#include "NameRegistry/Bucket.h"
#include "NameRegistry/EntryBC.h"
#include "Resources.h"
#include "NameRegistry/Node.h"
#include "INetLayer.h"

// Only the destructor needs the complete block and its Bucket array.
struct NameRegistry::Block
{
    Bucket items[0x1000];
    Block *next;
    ~Block()
    {
    }
};

namespace ECMemory
{
void __cdecl Free(void *p);
}

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

template __declspec(noinline) std::vector<void *>::~vector();

// From src/Core/0x00A32240_NameRegistry_Entry44_Entry44.cpp
// FUNCTION: 0x00A32240
NameRegistry::Entry44::~Entry44()
{
}

// From src/Core/0x00A322A0_NameRegistry_Entry40_Entry40.cpp
// FUNCTION: 0x00A322A0 NameRegistry::Entry40::~Entry40

// From src/Core/0x00A32300_NameRegistry_HashName.cpp
// FUNCTION: 0x00A32300
unsigned NameRegistry::HashName(unsigned short *name)
{
    unsigned *table = hashTable;
    if (table != 0 && name != 0)
    {
        unsigned h = 0;
        unsigned len = (unsigned)wcslen((const wchar_t *)name);
        unsigned i = 0;
        if (len != 0)
        {
            do
            {
                h = (table[name[i]] ^ h) + 0x200 + i;
                ++i;
            } while (i < len);
        }
        return h;
    }
    return 0;
}

// From src/Core/0x00A32360_NameRegistry_Bucket_Bucket.cpp
// FUNCTION: 0x00A32360
NameRegistry::Bucket::~Bucket()
{
    NameRegistry::Bucket *self = this;
    NameRegistryString *p = self->text4;
    if (p != 0)
    {
        p->~ECString();
        ::operator delete(p);
        self->text4 = 0;
    }
}

// From src/Core/0x00A323E0_NameRegistry_EntryBC_EntryBC.cpp
// FUNCTION: 0x00A323E0
NameRegistry::EntryBC::~EntryBC()
{
    if (p8c)
        delete p8c;
    if (p90)
        delete[] p90;
    if (p94)
        delete p94;
    if (p98)
        delete p98;
    if (p9c)
        delete p9c;
    if (pa0)
        delete[] pa0;
    if (pa4)
        delete pa4;
    if (pa8)
        delete pa8;
}

// FUNCTION: 0x00A32510
NameRegistry::Node::~Node()
{
    Resources *r = res;
    if (r != 0)
    {
        r->Release();
        ::operator delete(r);
    }
}

// From src/Core/0x00A32580_NameRegistry_HashName.cpp
// FUNCTION: 0x00A32580
unsigned NameRegistry::HashName(NameRegistryString *name)
{
    unsigned *t = this->table;
    if (t == 0)
    {
        return 0;
    }
    unsigned h = 0;
    unsigned n = name->size();
    const unsigned short *s = (const unsigned short *)name->c_str();
    for (unsigned i = 0; i < n; ++i)
    {
        h = (t[s[i]] ^ h) + 0x200 + i;
    }
    return h;
}

// From src/Core/0x00A325D0_NameRegistry_RemoveEntry.cpp
// FUNCTION: 0x00A325D0
int NameRegistry::RemoveEntry(int kind, int index)
{
    unsigned hash = 0;
    if (kind == 1)
    {
        hash = HashName((NameRegistryString *)&items[index]);
    }
    else if (kind == 2)
    {
        hash = HashName((unsigned short *)slots[index].name.c_str());
    }
    else if (kind == 3)
    {
        hash = HashName(&names[index]);
    }

    unsigned slot = hash & 0x3fff;
    unsigned last = (slot - 1) & 0x3fff;
    for (; ((*(unsigned *)((int)ptrFF4 + slot * 12) != hash || *(int *)((int)ptrFF4 + slot * 12 + 4) != kind) ||
            *(int *)((int)ptrFF4 + slot * 12 + 8) != index) &&
           slot != last;
         slot = (slot + 1) & 0x3fff)
    {
    }

    int off = slot * 12;
    if (*(int *)((int)ptrFF4 + off + 4) == kind && *(int *)((int)ptrFF4 + off + 8) == index &&
        *(unsigned *)((int)ptrFF4 + off) == hash)
    {
        *(int *)((int)ptrFF4 + off) = 0;
        *(int *)((int)ptrFF4 + off + 4) = 0;
        *(int *)((int)ptrFF4 + off + 8) = 0;
    }
    return 0;
}

// From src/Core/0x00A326D0_NameRegistry_FreeTables.cpp
// FUNCTION: 0x00A326D0
void NameRegistry::FreeTables()
{
    if (p1400 != 0)
    {
        operator delete(p1400);
    }
    if (p1428 != 0)
    {
        delete[] (EntryBC *)p1428;
    }
    if (p1480 != 0)
    {
        delete[] (Entry44 *)p1480;
    }
    for (int i = 0x2e; i >= 0; --i)
    {
        RemoveEntry(2, i);
    }
    if (p4 != 0)
    {
        delete[] (Slot *)p4;
    }
    if (p14a8 != 0)
    {
        delete[] (Slot *)p14a8;
        p14a8 = 0;
    }
    if (p14ac != 0)
    {
        delete[] (Entry40 *)p14ac;
        p14ac = 0;
    }
    if (p151c != 0)
    {
        delete[] (NameRegistryString *)p151c;
        p151c = 0;
    }
    if (p1518 != 0)
    {
        operator delete(p1518);
        p1518 = 0;
    }
    if (p18 != 0)
    {

        for (int i = 0; i < 0x100; ++i)
        {
            if (((NameRegistryString **)p18)[i] != 0)
            {
                NameRegistryString *e = ((NameRegistryString **)p18)[i];
                if (e != 0)
                {
                    delete e;
                }
                ((NameRegistryString **)p18)[i] = 0;
            }
        }
        operator delete(p18);
        p18 = 0;
        for (int i = 0; i < 0x10; ++i)
        {
            Node *n = arr143c[i];
            if (n != 0)
            {
                delete n;
            }
            arr143c[i] = 0;
        }
    }
}

// From src/Core/0x00A328A0_NameRegistry_NameRegistry.cpp
// FUNCTION: 0x00A328A0
NameRegistry::~NameRegistry()
{
    FreeTables();
    if (ptrFF4 != 0)
    {
        ECMemory::Free(ptrFF4);
        ptrFF4 = 0;
    }
    if (ptrFF0 != 0)
    {
        ECMemory::Free(ptrFF0);
        ptrFF0 = 0;
    }
    if (ptr9dc8 != 0)
    {
        ECMemory::Free(ptr9dc8);
        ptr9dc8 = 0;
    }
    Block *p = blocks;
    while (p != 0)
    {
        Block *cur = p;
        p = cur->next;
        cur->~Block();
        ECMemory::Free(cur);
    }
}

// From src/Network/0x00A32B20_INetLayer_INetLayer.cpp
// FUNCTION: 0x00A32B20
inline INetLayer::~INetLayer()
{
}

#pragma inline_depth(0)
void dao_emit_INetLayer_dtor(INetLayer *p)
{
    p->INetLayer::~INetLayer();
}
#pragma inline_depth()
