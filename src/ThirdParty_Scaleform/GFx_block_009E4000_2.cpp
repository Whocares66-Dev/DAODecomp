#include <string.h>

struct GMemory
{
    static void *__stdcall Alloc(unsigned int size);
    static void __stdcall Free(void *ptr);
};

// Copy-assigns a growable array of 4-byte elements: {size, capacity, data}.
struct GArrayU32
{
    unsigned int size;
    unsigned int capacity;
    unsigned int *data;
    GArrayU32 &operator=(const GArrayU32 &other);
};

struct Pair24
{
    unsigned a, b, c, d, e, f;
};

struct Array
{
    int count;
    int unk4, unk8;
    Pair24 **blocks;
};

void FUN_009E3BF0(Pair24 *, Pair24 *);

__forceinline Pair24 &at(Array *array, unsigned index)
{
    return array->blocks[index >> 6][index & 63];
}

// Quicksorts the paged array, using insertion sort for partitions of at most
// nine elements.

struct Entry
{
    unsigned first;
    unsigned second;
};
class GFx_PagedPairArray
{
  public:
    unsigned count;
    unsigned capacity;
    int pad08;
    Entry **pages;
    void FUN_009E4BD0(unsigned);
    void Add(const Entry &entry);
};
// Appends an 8-byte entry to a paged table (1024 entries per page), growing it
// when needed.

struct Pair
{
    unsigned a, b;
};
struct Storage
{
    unsigned count;
    unsigned capacity;
    int pad08;
    Pair **blocks;
    void FUN_009D7930(unsigned);
    void Insert(Pair *);
};
// Stores a two-word value in a 64-entry block.

// From src/ThirdParty_Scaleform/0x009E4980_FUN_009E4980.cpp
// FUNCTION: 0x009E4980
GArrayU32 &GArrayU32::operator=(const GArrayU32 &other)
{
    if (&other != this)
    {
        unsigned int n = other.capacity;
        size = 0;
        if (n > capacity)
        {
            if (data)
                GMemory::Free(data);
            capacity = n;
            data = n ? (unsigned int *)GMemory::Alloc(n * 4) : 0;
        }
        size = other.size;
        if (size)
            memcpy(data, other.data, size * 4);
    }
    return *this;
}

// From src/ThirdParty_Scaleform/0x009E53E0_FUN_009E53E0.cpp
// FUNCTION: 0x009E53E0
void FUN_009E53E0(Array *array, bool(__cdecl *less)(Pair24 *, Pair24 *), int end)
{
    Pair24 saved[4];
    if (!end)
        end = array->count;
    if (end < 2)
        return;

    int stack[80];
    struct State
    {
        int *top;
        int begin;
    } state;
    state.top = stack;
    state.begin = 0;

    for (;;)
    {
        if (end - state.begin > 9)
        {
            Pair24 *middle = &at(array, (end - state.begin) / 2 + state.begin);
            Pair24 *first = &at(array, state.begin);
            saved[3] = *first;
            *first = *middle;
            *middle = saved[3];

            unsigned left = state.begin + 1, right = end - 1;
            if (less(&at(array, right), &at(array, left)))
                FUN_009E3BF0(&at(array, right), &at(array, left));
            if (less(&at(array, state.begin), &at(array, left)))
                FUN_009E3BF0(&at(array, state.begin), &at(array, left));
            if (less(&at(array, right), &at(array, state.begin)))
                FUN_009E3BF0(&at(array, right), &at(array, state.begin));

            for (;;)
            {
                do
                {
                    ++left;
                } while (less(&at(array, left), &at(array, state.begin)));
                do
                {
                    --right;
                } while (less(&at(array, state.begin), &at(array, right)));
                if ((int)left > (int)right)
                    break;

                Pair24 *high = &at(array, right);
                Pair24 *low = &at(array, left);
                saved[0] = *low;
                *low = *high;
                *high = saved[0];
            }

            Pair24 *split = &at(array, right);
            Pair24 *pivot = &at(array, state.begin);
            saved[1] = *pivot;
            *pivot = *split;
            *split = saved[1];

            if ((int)right - state.begin > end - (int)left)
            {
                state.top[0] = state.begin;
                state.top[1] = right;
                state.begin = left;
            }
            else
            {
                state.top[0] = left;
                state.top[1] = end;
                end = right;
            }
            state.top += 2;
        }
        else
        {
            for (int j = state.begin, i = j + 1; i < end; j = i, ++i)
            {
                while (less(&at(array, j + 1), &at(array, j)))
                {
                    Pair24 *previous = &at(array, j);
                    Pair24 *current = &at(array, j + 1);
                    saved[2] = *current;
                    *current = *previous;
                    *previous = saved[2];
                    if (j == state.begin)
                        break;
                    --j;
                }
            }
            if (state.top <= stack)
                break;
            state.top -= 2;
            state.begin = state.top[0];
            end = state.top[1];
        }
    }
}

// From src/ThirdParty_Scaleform/0x009E5E50_FUN_009E5E50.cpp
// FUNCTION: 0x009E5E50
void GFx_PagedPairArray::Add(const Entry &entry)
{
    unsigned index = count >> 10;
    if (index >= capacity)
        FUN_009E4BD0(index);
    unsigned slot = count & 0x3ff;
    Entry *page = pages[index];
    page[slot] = entry;
    ++count;
}

// From src/ThirdParty_Scaleform/0x009E5ED0_FUN_009E5ED0.cpp
// FUNCTION: 0x009E5ED0
void Storage::Insert(Pair *value)
{
    unsigned block = count >> 6;
    if (block >= capacity)
        FUN_009D7930(block);
    blocks[block][count & 63] = *value;
    ++count;
}
