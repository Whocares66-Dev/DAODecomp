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

// From src/ThirdParty_Scaleform/0x009E49F0_FUN_009E49F0.cpp
// FUNCTION: 0x009E49F0
unsigned *__fastcall FUN_009E49F0(unsigned *self, void *, const unsigned *other)
{
    if (other != self)
    {
        unsigned capacity = other[1];
        self[0] = 0;
        if (capacity > self[1])
        {
            if (self[2])
                GMemory::Free((void *)self[2]);
            self[1] = capacity;
            self[2] = (unsigned)(capacity ? GMemory::Alloc(capacity * 12) : 0);
        }
        self[0] = other[0];
        if (self[0])
            memcpy((void *)self[2], (void *)other[2], self[0] * 12);
    }
    return self;
}

// From src/ThirdParty_Scaleform/0x009E4A80_FUN_009E4A80.cpp
// FUNCTION: 0x009E4A80
void PageTable::FUN_009E4A80(unsigned int index)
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
    pages[index] = GMemory::Alloc(0xe00);
    count++;
}

// From src/ThirdParty_Scaleform/0x009E4C40_FUN_009E4C40.cpp
// FUNCTION: 0x009E4C40
void __fastcall FUN_009E4C40(unsigned int *self, void *, unsigned int index)
{
    if (index >= self[2])
    {
        unsigned int newCap = self[4] + self[2];
        void **newPages = (void **)GMemory::Alloc(newCap * sizeof(void *));
        if (self[3])
        {
            memcpy(newPages, (void *)self[3], self[1] * 4);
            if (self[3])
                GMemory::Free((void *)self[3]);
        }
        self[2] += self[4];
        self[3] = (unsigned int)newPages;
    }
    ((void **)self[3])[index] = GMemory::Alloc(0x400);
    self[1]++;
}

// From src/ThirdParty_Scaleform/0x009E4D20_FUN_009E4D20.cpp
// FUNCTION: 0x009E4D20
void FUN_009E4D20(Array *array, Compare compare)
{
    unsigned left = 0;
    int i = 1;
    int count = array->count;
    for (; i < count; ++i)
    {
        while (compare(&Get(array, left + 1), &Get(array, left)))
        {
            Element *a = &Get(array, left);
            Element *b = &Get(array, left + 1);
            Element temp = *b;
            *b = *a;
            *a = temp;
            if ((int)left <= 0)
                break;
            --left;
        }
        left = i;
    }
}

// From src/ThirdParty_Scaleform/0x009E4ED0_FUN_009E4ED0.cpp
// FUNCTION: 0x009E4ED0
void FUN_009E4ED0(SortArray<unsigned> &arr, SortLess less, int end)
{
    if (!end)
        end = arr.size;
    if (end < 2)
        return;
    const SortArray<unsigned> &indices = arr;
    int stack[80];
    int *sp = stack;
    int start = 0;
    for (;;)
    {
        int len = end - start;
        int i = start;
        int j;
        if (len > 9)
        {
            swapIndex(arr[i], arr[start + len / 2]);
            ++i;
            j = end - 1;
            if (less(indices[j], indices[i]))
            {
                swapIndex(arr[j], arr[i]);
            }
            if (less(indices[start], indices[i]))
            {
                swapIndex(arr[start], arr[i]);
            }
            if (less(indices[j], indices[start]))
            {
                swapIndex(arr[j], arr[start]);
            }
            for (;;)
            {
                do
                {
                    ++i;
                } while (less(indices[i], indices[start]));
                do
                {
                    --j;
                } while (less(indices[start], indices[j]));
                if (i > j)
                    break;
                swapIndex(arr[i], arr[j]);
            }
            swapIndex(arr[start], arr[j]);
            if (j - start > end - i)
            {
                sp[0] = start;
                sp[1] = j;
                start = i;
            }
            else
            {
                sp[0] = i;
                sp[1] = end;
                end = j;
            }
            sp += 2;
        }
        else
        {
            j = start;
            i = j + 1;
            for (; i < end; j = i, ++i)
            {
                for (; less(indices[j + 1], indices[j]); --j)
                {
                    swapIndex(arr[j + 1], arr[j]);
                    if (j == start)
                        break;
                }
            }
            if (sp <= stack)
                break;
            sp -= 2;
            end = sp[1];
            start = sp[0];
        }
    }
}

// From src/ThirdParty_Scaleform/0x009E5E90_FUN_009E5E90.cpp
// FUNCTION: 0x009E5E90
void Buffer::FUN_009E5E90(const void *value)
{
    unsigned i = index >> 4;
    if (i >= capacity)
        FUN_009E4AF0(i);
    unsigned char *dst = chunks[i] + (index & 15) * 28;
    memcpy(dst, value, 28);
    ++index;
}

// From src/ThirdParty_Scaleform/0x009E5F10_FUN_009E5F10.cpp
// FUNCTION: 0x009E5F10
void FUN_009E5F10::Add(const unsigned *value)
{
    unsigned block = count >> 6;
    if (block >= capacity)
        FUN_009E4B60(block);
    unsigned *dst = (unsigned *)((char *)blocks[block] + (count & 0x3f) * 24);
    dst[0] = value[0];
    dst[1] = value[1];
    dst[2] = value[2];
    dst[3] = value[3];
    dst[4] = value[4];
    dst[5] = value[5];
    ++count;
}

// From src/ThirdParty_Scaleform/0x009E5F70_FUN_009E5F70.cpp
// FUNCTION: 0x009E5F70
void FUN_009E5F70::FUN_009E5F70_method(unsigned *value)
{
    unsigned index = count >> 8;
    if (index >= capacity)
        FUN_009E4C40(index);
    data[index][count & 0xff] = *value;
    ++count;
}

// From src/ThirdParty_Scaleform/0x009E5FB0_FUN_009E5FB0.cpp
// FUNCTION: 0x009E5FB0
void FUN_009E5FB0_Class::FUN_009E5FB0(const Value12 &value)
{
    unsigned slot = index >> 10;
    if (slot >= capacity)
        FUN_009E4CB0(slot);
    Value12 *dest = blocks[slot] + (index & 0x3ff);
    *dest = value;
    ++index;
}
