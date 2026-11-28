#include <string.h>

struct Dest;
struct Entry
{
    float x, y;
    int color;
};
struct Color
{
    char flag;
    char pad[3];
    unsigned value;
    char rest[32];
};
struct Renderer
{
    virtual void f0();
    virtual void Set(void *, float, float, int);
    virtual void f8();
    virtual void fC();
    virtual void SetColor(void *, unsigned);
    virtual void SetOther(void *, unsigned);
};
struct Format
{
    int unk0;
    int stride;
    Renderer *renderer;
};
struct ArrayData
{
    int unk0, unk4;
    char *data;
    Format *format;
    void FUN_009E33E0(unsigned);
};
// The unnamed resize helper consumes ecx and one stack argument; edx is unused.
class Owner
{
  public:
    unsigned count;
    char pad4[8];
    Entry **chunks;
    char pad10[0x74];
    Color *colors;
    int colorCount;
    char pad8c[4];
    unsigned color;
    void Fill(void *, Dest *);
    bool FUN_009EC010(ArrayData *, Dest *, float);
};
// Builds scaled entries and assigns their colors before filling the
// destination.

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    __forceinline GArrayDataBase() : data(0), size(0), capacity(0)
    {
    }
    void Resize(unsigned newSize);
};

struct Count
{
    unsigned value;
};
void __fastcall FUN_009E33E0(void *, Count);
class FUN_009EC480
{
  public:
    FUN_009EC480 *array;

    GArrayDataBase<int> storage;
    FUN_009EC480(FUN_009EC480 *value, unsigned count);
};
// Initializes the array and fills its entries with -1.

// Constructor: zeroes 52 floats and 11 flag bytes.
struct FUN_009ECBB0_State
{
    float f[52];
    bool b[11];
    FUN_009ECBB0_State();
};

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

    void FUN_009EDA30(unsigned int index);
};

// Allocates a 0x300-byte page at slot `index`, growing the page pointer table
// first if needed.

struct Value
{
    float x, y;
    unsigned z;
};
struct Buffer
{
    unsigned count, capacity;
    int unk8;
    Value **blocks;
    void FUN_009EDA30(unsigned index);
};
struct FUN_009EDAA0_Type
{
    int pad0[0x11];
    Buffer buffer;
    unsigned Add(float a, float b, unsigned c);
};
// Appends a three-component value to a chunked buffer.

// From src/ThirdParty_Scaleform/0x009EC010_FUN_009EC010.cpp
// FUNCTION: 0x009EC010
bool Owner::FUN_009EC010(ArrayData *array, Dest *out, float scale)
{
    array->FUN_009E33E0(count);
    int n = colors ? colorCount : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &chunks[i >> 6][i & 63];
        float y = e->y * scale;
        char *p = array->data + array->format->stride * i;
        Renderer *r = array->format->renderer;
        r->Set(p, scale * e->x, y, 0);
        int c = e->color;
        if (c == -1)
            r->SetOther(p, color);
        else
        {
            c &= 0xbfffffff;
            if (c >= n)
                r->SetColor(p, -1);
            else if (!colors[c].flag)
            {
                unsigned v = colors[c].value;
                unsigned char *b = (unsigned char *)&v;
                unsigned original = v;
                b[0] = (unsigned char)(original >> 16);
                b[2] = (unsigned char)original;
                r->SetColor(p, v);
            }
            r->SetOther(p, color | 0xff000000);
        }
    }
    Fill(array, out);
    return true;
}

// From src/ThirdParty_Scaleform/0x009EC480_FUN_009EC480.cpp
// FUNCTION: 0x009EC480
FUN_009EC480::FUN_009EC480(FUN_009EC480 *value, unsigned count) : array(value)
{
    Count c = {count};
    FUN_009E33E0(array, c);
    storage.Resize(count);
    for (unsigned i = 0; i < storage.size; ++i)
        storage.data[i] = -1;
}

// From src/ThirdParty_Scaleform/0x009ECBB0_FUN_009ECBB0.cpp
// FUNCTION: 0x009ECBB0
FUN_009ECBB0_State::FUN_009ECBB0_State()
{
    f[0] = 0.0f;
    f[1] = 0.0f;
    b[0] = false;
    f[2] = 0.0f;
    b[1] = false;
    f[3] = 0.0f;
    b[2] = false;
    f[4] = 0.0f;
    b[3] = false;
    f[5] = 0.0f;
    b[4] = false;
    f[6] = 0.0f;
    b[5] = false;
    f[7] = 0.0f;
    b[6] = false;
    f[8] = 0.0f;
    b[7] = false;
    f[9] = 0.0f;
    b[8] = false;
    f[10] = 0.0f;
    b[9] = false;
    f[11] = 0.0f;
    b[10] = false;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 0.0f;
    f[16] = 0.0f;
    f[17] = 0.0f;
    f[18] = 0.0f;
    f[19] = 0.0f;
    f[20] = 0.0f;
    f[21] = 0.0f;
    f[22] = 0.0f;
    f[23] = 0.0f;
    f[24] = 0.0f;
    f[25] = 0.0f;
    f[26] = 0.0f;
    f[27] = 0.0f;
    f[28] = 0.0f;
    f[29] = 0.0f;
    f[30] = 0.0f;
    f[31] = 0.0f;
    f[32] = 0.0f;
    f[33] = 0.0f;
    f[34] = 0.0f;
    f[35] = 0.0f;
    f[36] = 0.0f;
    f[37] = 0.0f;
    f[38] = 0.0f;
    f[39] = 0.0f;
    f[40] = 0.0f;
    f[41] = 0.0f;
    f[42] = 0.0f;
    f[43] = 0.0f;
    f[44] = 0.0f;
    f[45] = 0.0f;
    f[46] = 0.0f;
    f[47] = 0.0f;
    f[48] = 0.0f;
    f[49] = 0.0f;
    f[50] = 0.0f;
    f[51] = 0.0f;
}

// From src/ThirdParty_Scaleform/0x009EDA30_FUN_009EDA30.cpp
// FUNCTION: 0x009EDA30
void PageTable::FUN_009EDA30(unsigned int index)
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
    pages[index] = GMemory::Alloc(0x300);
    count++;
}

// From src/ThirdParty_Scaleform/0x009EDAA0_FUN_009EDAA0.cpp
// FUNCTION: 0x009EDAA0
unsigned FUN_009EDAA0_Type::Add(float a, float b, unsigned c)
{
    Value v = {a, b, c};
    Buffer *s = &buffer;
    unsigned index = s->count >> 6;
    if (index >= s->capacity)
        s->FUN_009EDA30(index);
    s->blocks[index][s->count & 63] = v;
    ++s->count;
    return ((volatile Buffer *)s)->count - 1;
}
