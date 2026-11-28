#include <string.h>

struct Entry
{
    int pad0[5];
    int key;
    int pad18[4];
};
struct FUN_009DC040_Arg
{
    int unk0;
    int unk4;
};
int FUN_009DC040(FUN_009DC040_Arg *, const int &, Entry *const volatile &);
struct FUN_009DBEF0_t
{
    Entry *base;
    int unk4, unk8, count;
    int unk10, unk14;
    unsigned char flag18, flag19;
    void *Find(int);
    void FUN_009DC4E0(int, Entry *);
    Entry *FUN_009DC580(Entry *volatile param);
};
// Generates an unused key, inserts the supplied entry, and returns its array
// slot.

struct Element
{
    int unk0[5];
    int unk14;
    int unk18[4];
};
struct Array
{
    Element *data;
    unsigned size;
    int unk8[4];
    bool unk18, unk19;
    void FUN_00991A30(unsigned);
    bool FUN_009DC640(int);
};
// Removes the first element whose field at offset 0x14 matches the argument.

struct Node
{
    int pad[1143];
    Node *next;
};
struct Buffer
{
    Node *head;
    int unk4;
    int unk8;
    int unkC;
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}

// Clears the buffer and frees its linked nodes.

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
struct Allocator
{
    void *first;
    void *current;
    unsigned count;
    void *freeList;
    void *Get();
};
// Returns one 0x24-byte item from the current block, recycled list, or a new
// block.

// From src/ThirdParty_Scaleform/0x009DC580_FUN_009DC580.cpp
// FUNCTION: 0x009DC580
Entry *FUN_009DBEF0_t::FUN_009DC580(Entry *volatile param)
{
    flag18 = 0;
    flag19 = 0;
    int key;
    do
    {
        key = ++count;
    } while (Find(key));
    Entry *temp = param;
    temp->key = key;
    int result = FUN_009DC040((FUN_009DC040_Arg *)this, temp->key, param);
    FUN_009DC4E0(result, temp);
    return base + result;
}

// From src/ThirdParty_Scaleform/0x009DC640_FUN_009DC640.cpp
// FUNCTION: 0x009DC640
bool Array::FUN_009DC640(int value)
{
    unsigned count = size;
    for (unsigned i = 0; i < count; ++i)
    {
        if (data[i].unk14 == value)
        {
            if (count == 1)
                FUN_00991A30(0);
            else
            {
                memmove(data + i, data + i + 1, (count - i - 1) * sizeof(Element));
                --size;
            }
            unk18 = false;
            unk19 = false;
            return true;
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009DD1E0_FUN_009DD1E0.cpp
// FUNCTION: 0x009DD1E0
void __fastcall FUN_009DD1E0(Buffer *self)
{
    Node *node = self->head;
    while (node)
    {
        Node *next = node->next;
        GMemory::Free(node);
        node = next;
    }
    self->head = 0;
    self->unk4 = 0;
    self->unk8 = 0x7f;
    self->unkC = 0;
}

// From src/ThirdParty_Scaleform/0x009DD220_FUN_009DD220.cpp
// FUNCTION: 0x009DD220
void *Allocator::Get()
{
    void *item = freeList;
    if (item)
    {
        freeList = *(void **)((char *)item + 0x10);
        return item;
    }
    if (count < 0x7f)
    {
        void *base = current;
        return (char *)base + count++ * 0x24;
    }
    void *block = GMemory::Alloc(0x11e0);
    *(void **)((char *)block + 0x11dc) = 0;
    if (current)
    {
        *(void **)((char *)current + 0x11dc) = block;
        current = block;
        *(volatile unsigned *)&count = 1;
        return block;
    }
    first = block;
    current = block;
    *(volatile unsigned *)&count = 1;
    return block;
}
