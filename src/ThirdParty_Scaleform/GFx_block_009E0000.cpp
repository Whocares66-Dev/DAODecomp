#include <string.h>
#include "Elem16.h" // verified class header (tools/adopt.py)

typedef void (*Callback)();
extern void FUN_009E1130();
extern void FUN_009E1020();
extern void FUN_009E1200();
extern void FUN_009E12E0();
extern void FUN_009E1350(void *, int, int, int, int, void *, int, int, int, int, Callback);

class GFx_PagedPairArray
{
  public:
    void *entries;
    int FUN_009DECC0(int index);
    void *FUN_009E0160(int index);
};

struct FUN_009DF1C0_Class
{
    void FUN_009DF1C0(void *values, unsigned hash);
};
struct FUN_009E0210_Class
{
    void FUN_009E0210(unsigned *param_1, unsigned param_2);
};
struct Record
{
    unsigned *first;
    unsigned second;
};
// Computes a bytewise hash and forwards a two-word record.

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

    void FUN_009E1890(unsigned int index);
};

// Allocates a 0x4000-byte page at slot `index`, growing the page pointer table
// first if needed.

typedef bool(__cdecl *Compare)(int, int);
__forceinline void Swap(int &a, int &b)
{
    int tmp = a;
    a = b;
    b = tmp;
}
// Sorts an array using a supplied comparison function.

namespace GMemory
{
void __stdcall Free(void *ptr);
void *__stdcall Alloc(unsigned int size);
} // namespace GMemory

struct ScaleformBuffer12
{
    unsigned int length;
    unsigned int capacity;
    void *data;
    void FUN_009E1BE0(unsigned int requested, unsigned int extra);
};

// Resets length, reallocating storage of requested + extra 8-byte units when
// requested exceeds capacity.

class FUN_009E1CF0_Class
{
  public:
    unsigned count;
    unsigned capacity;
    int unk08;
    Elem16 **data;
    void FUN_009E1890(unsigned);
    void FUN_009E1CF0(const Elem16 &value);
};

// From src/ThirdParty_Scaleform/0x009E0160_FUN_009E0160.cpp
// FUNCTION: 0x009E0160
void *GFx_PagedPairArray::FUN_009E0160(int index)
{
    int result = FUN_009DECC0(index);
    if (result >= 0)
    {
        void *item = (char *)entries + result * 20 + 12;
        if (item)
            return (char *)item + 12;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009E0210_FUN_009E0210.cpp
// FUNCTION: 0x009E0210
void FUN_009E0210_Class::FUN_009E0210(unsigned *param_1, unsigned param_2)
{
    Record record;
    record.first = param_1;
    record.second = param_2;
    unsigned hash =
        ((unsigned)*(signed char *)((char *)param_1 + 0xb) & 255u) ^
        (unsigned)*(unsigned char *)((char *)param_1 + 9) * 2 ^ (unsigned)*(unsigned char *)((char *)param_1 + 10) ^
        (unsigned)*(unsigned char *)((char *)param_1 + 8) ^ (unsigned)*(unsigned char *)((char *)param_1 + 7) ^
        (unsigned)*(unsigned char *)((char *)param_1 + 6) ^ (unsigned)*(unsigned short *)((char *)param_1 + 4) ^
        (param_1[0] >> 6) ^ param_1[0];
    ((FUN_009DF1C0_Class *)this)->FUN_009DF1C0(&record, hash);
}

// From src/ThirdParty_Scaleform/0x009E1690_FUN_009E1690.cpp
// FUNCTION: 0x009E1690
bool FUN_009E1690(int *param_1, int *param_2)
{
    return *param_1 < *param_2;
}

// From src/ThirdParty_Scaleform/0x009E1890_FUN_009E1890.cpp
// FUNCTION: 0x009E1890
void PageTable::FUN_009E1890(unsigned int index)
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
    pages[index] = GMemory::Alloc(0x4000);
    count++;
}

// From src/ThirdParty_Scaleform/0x009E1900_FUN_009E1900.cpp
// FUNCTION: 0x009E1900
void FUN_009E1900(int **array, Compare compare, int end)
{
    int stack[80];
    int *top;
    int start;
    if (!end)
        end = (int)array[1];
    if (end < 2)
        return;
    top = stack;
    start = 0;
loop:
    if (end - start > 9)
    {
        int mid = (end - start) / 2 + start;
        Swap((*array)[start], (*array)[mid]);
        int left = start + 1;
        int right = end - 1;
        if (compare((*array)[right], (*array)[left]))
        {
            Swap((*array)[right], (*array)[left]);
        }
        if (compare((*array)[start], (*array)[left]))
        {
            Swap((*array)[start], (*array)[left]);
        }
        if (compare((*array)[right], (*array)[start]))
        {
            Swap((*array)[right], (*array)[start]);
        }
        for (;;)
        {
            do
            {
                ++left;
            } while (compare((*array)[left], (*array)[start]));
            do
            {
                --right;
            } while (compare((*array)[start], (*array)[right]));
            if (left > right)
                break;
            Swap((*array)[left], (*array)[right]);
        }
        Swap((*array)[start], (*array)[right]);
        if (right - start > end - left)
        {
            top[0] = start;
            top[1] = right;
            start = left;
        }
        else
        {
            top[0] = left;
            top[1] = end;
            end = right;
        }
        top += 2;
        goto loop;
    }
    int j = start;
    for (int i = start + 1; i < end; ++i)
    {
        while (compare((*array)[j + 1], (*array)[j]))
        {
            Swap((*array)[j + 1], (*array)[j]);
            if (j == start)
                break;
            --j;
        }
        j = i;
    }
    if (top <= stack)
        return;
    top -= 2;
    start = top[0];
    end = top[1];
    goto loop;
}

// From src/ThirdParty_Scaleform/0x009E1BE0_FUN_009E1BE0.cpp
// FUNCTION: 0x009E1BE0
void ScaleformBuffer12::FUN_009E1BE0(unsigned int requested, unsigned int extra)
{
    length = 0;
    if (requested > capacity)
    {
        if (data)
            GMemory::Free(data);
        capacity = extra + requested;
        data = capacity ? GMemory::Alloc(capacity * 8) : 0;
    }
    length = requested;
}

// From src/ThirdParty_Scaleform/0x009E1CF0_FUN_009E1CF0.cpp
// FUNCTION: 0x009E1CF0
void FUN_009E1CF0_Class::FUN_009E1CF0(const Elem16 &value)
{
    unsigned index = count >> 10;
    if (index >= capacity)
        FUN_009E1890(index);
    // The stored records use a 16-byte stride and a shallow four-word copy.
    memcpy(reinterpret_cast<char *>(data[index]) + (count & 0x3ff) * 16, &value, 16);
    ++count;
}
