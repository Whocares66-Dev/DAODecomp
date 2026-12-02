#include <stddef.h>
#include <string.h>

struct FUN_009E48F0_Source
{
    unsigned int count;
    unsigned int size;
    void *data;
};

struct FUN_009E48F0_Target
{
    unsigned int count;
    unsigned int size;
    void *data;
    FUN_009E48F0_Target &operator=(const FUN_009E48F0_Source &other);
};

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
void *__cdecl memcpy(void *dst, const void *src, size_t count);

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory
class BufferThing
{
  public:
    unsigned int unk0;
    unsigned int capacity;
    void *data;
    void Resize(unsigned int size, unsigned int extra);
};

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
void __stdcall Free(void *);
} // namespace GMemory
// Copies the contents of a 12-byte-element array.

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
    void FUN_009E4A80(unsigned int index);
};
// Allocates a page at the given index, growing the pointer table if needed.

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory
// Allocates a page at the requested slot, expanding the page table when
// necessary.

struct Element
{
    int a, b, c;
};
struct Array
{
    int count;
    int unk4, unk8;
    Element **blocks;
};
typedef bool(__cdecl *Compare)(Element *, Element *);
__forceinline Element &Get(Array *x, unsigned i)
{
    return x->blocks[i >> 6][i & 63];
}
// Sorts segmented 12-byte elements using the supplied comparison.

struct Entry
{
    int unk0, unk4;
};
struct Storage
{
    int pad[3];
    Entry **unkC;
};
typedef struct
{
    Storage *unk0;
    unsigned unk4;
    unsigned unk8;
    int unkC;
    Entry *unk10;
    int unk14, unk18, unk1C;
    bool unk20;
    bool FUN_009E4E50(int(__cdecl *fn)(Entry *));
} Iterator;
// Advances the iterator and applies a callback to the current entry.

struct SortValue
{
    float x, y;
};

template <class T> struct SortArray
{
    unsigned size, unk4, unk8;
    T **pages;

    __forceinline T &operator[](unsigned i)
    {
        unsigned page = i >> 10;
        unsigned offset = i & 1023;
        return pages[page][offset];
    }

    __forceinline const T &operator[](unsigned i) const
    {
        return pages[i >> 10][i & 1023];
    }
};

struct SortLess
{
    const SortArray<SortValue> *values;

    __forceinline bool operator()(unsigned a, unsigned b) const
    {
        return (*values)[a].y < (*values)[b].y;
    }
};

__forceinline void swapIndex(unsigned &a, unsigned &b)
{
    unsigned tmp = a;
    a = b;
    b = tmp;
}

// Sorts the indices by ascending y coordinate, using insertion sort for ranges
// of nine or fewer.

struct Buffer
{
    unsigned index;
    unsigned capacity;
    int unk08;
    unsigned char **chunks;
    void FUN_009E4AF0(unsigned);
    void FUN_009E5E90(const void *);
};

struct FUN_009E5F10
{
    unsigned count;
    unsigned capacity;
    int unk08;
    unsigned *blocks;
    void Add(const unsigned *value);
};
void __stdcall FUN_009E4B60(unsigned index);

struct FUN_009E5F70_Base
{
    unsigned count;
    unsigned capacity;
    int unk8;
    unsigned **data;
    void FUN_009E4C40(unsigned);
};
struct FUN_009E5F70 : FUN_009E5F70_Base
{
    void FUN_009E5F70_method(unsigned *value);
};

// Forwards a slot write into an indexed chunk, growing storage when needed.

struct Value12
{
    int a, b, c;
};
class FUN_009E5FB0_Class
{
  public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12 **blocks;
    void FUN_009E4CB0(unsigned);
    void FUN_009E5FB0(const Value12 &value);
};

// From src/ThirdParty_Scaleform/0x009E48F0_FUN_009E48F0.cpp
// FUNCTION: 0x009E48F0
FUN_009E48F0_Target &FUN_009E48F0_Target::operator=(const FUN_009E48F0_Source &other)
{
    count = other.count;
    size = other.size;
    data = size ? GMemory::Alloc(size) : 0;
    if (count != 0)
        memcpy(data, other.data, count);
    return *this;
}

// From src/ThirdParty_Scaleform/0x009E4930_FUN_009E4930.cpp
// FUNCTION: 0x009E4930
void BufferThing::Resize(unsigned int size, unsigned int extra)
{
    unk0 = 0;
    if (size > capacity)
    {
        if (data != 0)
            GMemory::Free(data);
        unsigned int total = extra + size;
        capacity = total;
        void *newData;
        if (total != 0)
            newData = GMemory::Alloc(total);
        else
            newData = 0;
        data = newData;
    }
}
