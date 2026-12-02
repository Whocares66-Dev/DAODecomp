#include "gfx/GMemory.h"
#include "gfx/GMatrix2D.h"
#include <string.h>
#include <math.h>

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
    char pad04[0x44];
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

struct Data
{
    void *ptr;
    unsigned unk4;
    unsigned unk8;
};
// Resizes an array of 28-byte entries while respecting its capacity flags.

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
        GMatrix2D m(matrix);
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
