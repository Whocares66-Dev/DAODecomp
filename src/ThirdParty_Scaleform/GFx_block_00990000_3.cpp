#include "gfx/GMemory.h"
#include <intrin.h>

struct Wrapped
{
    void FUN_00987AF0(void *);
};
struct Wrapper
{
    int pad0[4];
    void *FUN_00990E40(void *param);
};

struct ScaleformUnknown
{
    wchar_t *data;
    unsigned length;
    int FUN_00985120();
};

struct GFxTextCompositionString
{
    char pad0[0x1c];
    ScaleformUnknown text;
    char pad24[0x14];
    unsigned start;
};

struct ScaleformWrapper
{
    char pad0[0x1c];
    GFxTextCompositionString *composition;
    char pad20[8];
    unsigned unk28;
    char pad2C[4];
    struct
    {
        char pad0[0x1c];
        unsigned start;
    } *paragraph;
    char pad34[0x18];
    struct
    {
        char pad0[0x1c];
        unsigned index;
        void FUN_00987A10(unsigned count);
    } iterator;
    char pad6C[0x3c];
    unsigned unkA8;
    void FUN_00991180(unsigned count);
};

// Advances through composition text and moves the paragraph iterator by the
// remaining count.

struct Target
{
    int FUN_00998C40(int value);
};

struct Owner
{
    char pad0[0x11c];
    Target *target;
    int FUN_00991610(int value);
};

struct Entry
{
    unsigned short text[22];
    unsigned char length;
    char pad[3];
};
struct Array
{
    Entry *entries;
};
struct Key
{
    const unsigned short *text;
    int length;
};
class FUN_00990A10_Class
{
  public:
    int FUN_00990A10(const unsigned short *, int, const unsigned short *, volatile int);
};
// Searches sorted entries for a matching key.

struct ObjectView;
struct ObjectListener
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void OnChanged(ObjectView *, unsigned);
};
struct Obj
{
    void Set(int);
};
struct ObjectView
{
    char pad0[0x18];
    ObjectListener *listener;
    char pad1c[0x10];
    Obj field2c;
    char pad30[0x10];
    unsigned count;
    unsigned FUN_009918A0();
    bool FUN_00991C50(unsigned);
};
// Clamps a value to the allowed maximum, stores it and notifies the listener.

struct Object;
struct Methods
{
    void *unk0;
    void(__fastcall *unk4)(Object *, int);
};
struct Object
{
    int unk0;
    int unk4;
    Methods *unk8;
};
void __fastcall FUN_00924950(Object *);
struct State
{
    int unk0;
    Object *unk4;
    int pad8[5];
    Object *unk1C;
    int pad20[11];
    Object *unk4C;
    int pad50[7];
    Object *unk6C;
};
// Releases the objects held at offsets 0x6c, 0x4c, 0x1c, and 4.

struct ScaleformRef;
struct ScaleformRefOps
{
    void(__fastcall *addRef)(ScaleformRef *);
    void(__fastcall *release)(ScaleformRef *, int);
};
struct ScaleformRef
{
    int unk0, unk4;
    ScaleformRefOps *unk8;
};
struct ScaleformValue
{
    int data[8];
    ScaleformValue &FUN_009885E0(const ScaleformValue &);
};
void __fastcall FUN_00924950(int *);
struct Data
{
    int unk0;
    int *unk4;
    int unk8, unkC;
    float unk10;
    int unk14, unk18;
    ScaleformRef *unk1C;
    int unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C;
    float unk40, unk44, unk48;
    ScaleformValue unk4C;
    ScaleformRef *unk6C;
    int unk70;
    short unk74;
    int unk78, unk7C, unk80, unk84, unk88, unk8C, unk90, unk94, unk98, unk9C;
    float unkA0;
    char unkA4, unkA5;
    int unkA8;
};
// Copies the fields and updates reference counts.

void __fastcall FUN_00924950(void *);
struct Record
{
    int key;
    int unk4;
    void *value;
};
struct Table
{
    int unk0;
    int count;
    Record records[1];
};
__forceinline void clear(Table **owner, unsigned count)
{
    for (unsigned i = 0; i <= count; ++i)
    {
        Record *record = &(*owner)->records[i];
        if (record->key != -2)
        {
            if (record->value)
                FUN_00924950(record->value);
            record->key = -2;
        }
    }
    GMemory::Free(*owner);
    *owner = 0;
}
// Releases live records and their table.

// From src/ThirdParty_Scaleform/0x00991C50_FUN_00991C50.cpp
// FUNCTION: 0x00991C50
bool ObjectView::FUN_00991C50(unsigned value)
{
    bool changed = false;
    unsigned max = FUN_009918A0();
    if (value > max)
        value = max;
    if (count != value)
    {
        field2c.Set(value);
        ObjectListener *l = listener;
        if (l)
            l->OnChanged(this, value);
        changed = true;
    }
    return changed;
}

// From src/ThirdParty_Scaleform/0x00993AD0_FUN_00993AD0.cpp
// FUNCTION: 0x00993AD0
void __fastcall FUN_00993AD0(Table **owner)
{
    if (*owner)
        clear(owner, (*owner)->count);
}
