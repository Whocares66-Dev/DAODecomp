#include <string.h>
#include <math.h>

template <class T> struct GPoint
{
    T x, y;
};
struct __declspec(align(8)) GMatrix2D
{
    float m[6];
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    virtual bool v4(GPoint<float> *, int, GFxButtonCharacter *);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual GFxButtonCharacter *v17();
    char pad04[0x3c];
    GMatrix2D matrix;
    char pad60[0x38];
    struct Record
    {
        GMatrix2D matrix;
        char pad18[0x20];
        int unk38;
        char pad3c[8];
        int unk44;
    };
    struct Data
    {
        char pad0[0x14];
        Record *records;
        unsigned count;
    };
    Data *data;
    char pad9c[4];
    GFxButtonCharacter **children;
    unsigned count;
    GFxButtonCharacter *GetTopMostMouseEntity(GPoint<float> *p, int flags, GFxButtonCharacter *exclude);
};
// Tests visible button records after transforming the point into their local
// coordinates.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct Data
{
    void *ptr;
    unsigned unk4;
    unsigned unk8;
};
// Resizes an array of 28-byte entries while respecting its capacity flags.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct Entry
{
    int state;
    unsigned key;
    unsigned short word;
    unsigned char a, b;
    int rest;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_00973660(unsigned);
    void FUN_00973C70(Entry *, unsigned);
};
void __fastcall FUN_00933BA0(Holder *);

// Resizes the table and reinserts its occupied entries.

// From src/ThirdParty_Scaleform/0x00970730_FUN_00970730.cpp
// FUNCTION: 0x00970730
GFxButtonCharacter *GFxButtonCharacter::GetTopMostMouseEntity(GPoint<float> *p, int flags, GFxButtonCharacter *exclude)
{
    if (v3() && exclude != this)
    {
        GMatrix2D m;
        for (int j = 0; j < 6; ++j)
            m.m[j] = matrix.m[j];
        GPoint<float> local, hit;
        m.TransformByInverse(&local, *p);
        for (unsigned i = 0; i < data->count; ++i)
        {
            Record *r = &data->records[i];
            if (r->unk38 != 0x40000 && (r->unk44 & 1))
            {
                r->matrix.TransformByInverse(&hit, local);
                if (i < count)
                {
                    GFxButtonCharacter *child = children[i];
                    if (child && child->v17()->v4(&hit, 1, this))
                        return this;
                }
            }
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00973660_FUN_00973660.cpp
// FUNCTION: 0x00973660
void Holder::FUN_00973660(unsigned n)
{
    if (n <= 0)
    {
        FUN_00933BA0(this);
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float f = (float)log((float)(n - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    Table *p;
    *(Table *volatile *)&p = 0;
    p = (Table *)GMemory::Alloc(size * 16 + 8);
    p->count = 0;
    p->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        p->entries[i].state = -2;
    if (table)
    {
        unsigned mask = table->mask;
        unsigned count = mask + 1;
        __assume(mask != 0xffffffff);
        unsigned i = 0;
        do
        {
            Entry *e = &table->entries[i];
            if (e->state != -2)
            {
                unsigned *key = &e->key;
                unsigned hash = ((unsigned char *)key)[6] ^ ((unsigned char *)key)[7] ^
                                *(unsigned short *)((char *)key + 4) ^ (*key >> 6) ^ *key;
                ((Holder *)&p)->FUN_00973C70((Entry *)key, hash);
                e->state = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(table);
    }
    table = p;
}
