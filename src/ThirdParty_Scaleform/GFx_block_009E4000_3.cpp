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
