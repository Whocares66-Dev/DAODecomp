#include <string.h>

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory
struct PageTable
{
    int unk0;
    int count;
    unsigned int capacity;
    void **pages;
    int growBy;
    void FUN_009E4AF0(unsigned int index);
};
// Allocates a page at the requested index, growing the page table if necessary.

struct FUN_009E48F0_Source
{
    unsigned count, size;
    char *data;
};

struct FUN_009E48F0_Target
{
    unsigned count, size;
    char *data;
    FUN_009E48F0_Target &operator=(const FUN_009E48F0_Source &);
};

class BufferThing
{
  public:
    unsigned count, capacity;
    char *data;
    void Resize(unsigned size, unsigned extra);
};

namespace GMemory
{
void __stdcall Free(void *ptr);
}

// Sets an indexed byte, filling gaps with ones and clearing byte zero on first
// growth past it.

struct Entry
{
    int a, b, c, d;
    const char *text;
    int f;
};
struct Link
{
    int unk0;
    Entry *entry;
};
struct Context
{
    char pad0[0x2c];
    int offset;
    Entry *FUN_009E6E40(const char *);
    void FUN_009E6EA0(Link *, const char *);
};

// Updates the entry associated with a nonempty string.

// From src/ThirdParty_Scaleform/0x009E4AF0_FUN_009E4AF0.cpp
// FUNCTION: 0x009E4AF0
void PageTable::FUN_009E4AF0(unsigned int index)
{
    if (index >= capacity)
    {
        unsigned int newCap = growBy + capacity;
        void **newPages = (void **)GMemory::Alloc(newCap * sizeof(void *));
        if (pages)
        {
            memcpy(newPages, pages, count * 4);
            if (pages)
                GMemory::Free(pages);
        }
        capacity += growBy;
        pages = newPages;
    }
    pages[index] = GMemory::Alloc(0x1c0);
    count++;
}

// From src/ThirdParty_Scaleform/0x009E59A0_FUN_009E59A0.cpp
// FUNCTION: 0x009E59A0
void __fastcall FUN_009E59A0(char *self, void *, unsigned index, char value)
{
    unsigned oldCount = *(unsigned *)(self + 0x24);
    BufferThing *buffer = (BufferThing *)(self + 0x24);
    unsigned offset;

    if (index >= oldCount)
    {
        if (index >= *(unsigned *)(self + 0x28))
        {
            FUN_009E48F0_Target copy;
            copy = *(FUN_009E48F0_Source *)buffer;
            buffer->Resize(index + 1, 0x20);

            unsigned count = copy.count;
            for (offset = 0; offset < count; ++offset)
            {
                buffer->data[buffer->count] = copy.data[offset];
                ++buffer->count;
            }
            if (copy.data)
                GMemory::Free(copy.data);
        }

        if (buffer->count <= index)
        {
            unsigned remaining = index - buffer->count + 1;
            do
            {
                char *bytes = buffer->data;
                offset = static_cast<volatile unsigned &>(buffer->count);
                bytes[offset] = 1;
                ++buffer->count;
            } while (--remaining);
        }
    }

    *(index + *(char **)(self + 0x2c)) = value;
    if (!oldCount && index > 0)
        **(char **)(self + 0x2c) = 0;
}

// From src/ThirdParty_Scaleform/0x009E6EA0_FUN_009E6EA0.cpp
// FUNCTION: 0x009E6EA0
void Context::FUN_009E6EA0(Link *link, const char *text)
{
    if (text[offset])
    {
        Entry *e = link->entry;
        if (!e)
        {
            link->entry = FUN_009E6E40(text);
            return;
        }
        if (e->text != text && e->a)
        {
            Entry *dest = FUN_009E6E40(text);
            *dest = *link->entry;
            e = link->entry;
            e->a = 0;
            e->b = -1;
            e->c = -1;
            e->d = -1;
            e->f = 0;
            e->text = text;
            return;
        }
        e->text = text;
    }
}
