#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

class GFxFont : public GRefCountBaseImpl
{
  public:
    float unk10, unk14, unk18;
    int unk1C;
    virtual ~GFxFont() throw();
    __forceinline GFxFont() throw() : unk10(0.0), unk14(0.0), unk18(0.0), unk1C(0)
    {
        SetRefCountMode(1);
    }
};
template <class T> class GPodVector
{
  public:
    T *unk0;
    int unk4, unk8;
    __forceinline GPodVector() throw() : unk0(0), unk4(0), unk8(0)
    {
    }
};
class Stub
{
  public:
    void SetDword_0x0(unsigned int) throw();
};
template <class T> class GFxCompactedFont : public GRefCountBaseImpl
{
  public:
    Stub unk10;
    int unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    virtual ~GFxCompactedFont() throw();
    __forceinline GFxCompactedFont(T *p) throw()
    {
        unk10.SetDword_0x0((unsigned int)p);
        unk24 = 0;
        unk28 = 0;
        unk2C = 0;
    }
};
// The compacted glyph data's own block (both instantiations share the deleting
// destructor 0x00960550).
template <class T> GFxCompactedFont<T>::~GFxCompactedFont() throw()
{
    if (unk2C)
        GMemory::Free((void *)unk2C);
}
class GFxFontDataCompactedGfx : public GFxFont
{
  public:
    int unk20;
    GPodVector<unsigned char> unk24;
    GFxCompactedFont<GPodVector<unsigned char> > unk30;
    virtual ~GFxFontDataCompactedGfx() throw();
    GFxFontDataCompactedGfx();
};
// Initializes a compacted font and its backing vector.
// From src/ThirdParty_Scaleform/0x00961010_FUN_00961010.cpp
// FUNCTION: 0x00961010
GFxFontDataCompactedGfx::GFxFontDataCompactedGfx() : unk20(0), unk30(&unk24)
{
}

struct GMatrix2D
{
    float v[6];
    void SetIdentity();
};
namespace GRenderer
{
struct Cxform
{
    float v[8];
    Cxform();
};
} // namespace GRenderer
struct GFxSprite;
struct Context
{
    char pad[0x1c];
    void *unk1C;
    void FUN_009D69C0(int *);
    void FUN_009D6A40();
};
struct Object
{
    void FUN_009DBD30(int *, GMatrix2D *, GRenderer::Cxform *, int, bool);
};
struct AnonymousThis
{
    void FUN_009DAEB0(int *);
};
struct GFxSprite
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    char pad4[0x64];
    unsigned short unk68;
    char pad6a[0xa];
    Context *unk74;
    char pad78[0x14];
    unsigned short unk8C;
    char pad8e[0x16];
    AnonymousThis unkA4;
    char padA8[0x10c];
    Object *unk1B4;
    char pad1b8[0xc];
    int *unk1C4;
    int *FUN_00965460();
    void FUN_009665D0(void *);
    void FUN_0097B040(GMatrix2D *);
    void FUN_0097B100(GRenderer::Cxform *);
    int FUN_0097B140();
    void FUN_00967580(int *);
};
void __fastcall FUN_009D69C0(int *, void *, int *);
void __fastcall FUN_009D6A40(int *);
void __fastcall FUN_009DAEB0(int *, void *, int *);
void __fastcall FUN_009DBD30(void *, void *, int *, GMatrix2D *, GRenderer::Cxform *, int, bool);
// Draws the sprite and its associated display objects.
// From src/ThirdParty_Scaleform/0x00967580_FUN_00967580.cpp
// FUNCTION: 0x00967580
void GFxSprite::FUN_00967580(int *p)
{
    unsigned short flags = unk8C;
    if ((flags & 3) == 1 || (flags & 0x8000))
    {
        int old = p[7];
        p[7] = (int)unk74->unk1C + 0x1c;
        int *item = FUN_00965460();
        bool pushed = false;
        if (item)
        {
            if ((*(bool(__thiscall ***)(int *))item)[0x98 / 4](item) && !(*(unsigned char *)((char *)item + 0x1c8) & 4))
            {
                ((Context *)p)->FUN_009D69C0(item);
                pushed = true;
            }
            else
                FUN_009665D0(0);
        }
        if (unk1B4)
        {
            GMatrix2D m;
            m.SetIdentity();
            FUN_0097B040(&m);
            GRenderer::Cxform c;
            FUN_0097B100(&c);
            int x = FUN_0097B140();
            unk1B4->FUN_009DBD30(p, &m, &c, x, unk68 > 0);
        }
        if (!unk1C4)
            unkA4.FUN_009DAEB0(p);
        else
        {
            int *r = *(int **)(*p + 0x14);
            (*(void(__thiscall ***)(int *, int *))r)[0x30 / 4](r, unk1C4 + 2);
            unkA4.FUN_009DAEB0(p);
            r = *(int **)(*p + 0x14);
            (*(void(__thiscall ***)(int *))r)[0x34 / 4](r);
        }
        p[7] = old;
        v58();
        if (pushed)
            ((Context *)p)->FUN_009D6A40();
    }
}

class GFxButtonCharacter
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(int);
    char pad04[0x8a];
    char unk8E;
    char pad8F[0x11];
    GFxButtonCharacter **unkA0;
    unsigned unkA4;
    void FUN_00970C10(int);
};
// Stores a flag and forwards it to each non-null child.
// From src/ThirdParty_Scaleform/0x00970C10_FUN_00970C10.cpp
// FUNCTION: 0x00970C10
void GFxButtonCharacter::FUN_00970C10(int value)
{
    unsigned count = unkA4;
    unk8E = (char)value;
    for (unsigned i = 0; i < count; ++i)
    {
        GFxButtonCharacter *child = unkA0[i];
        if (child)
            child->v39(value);
    }
}

struct FreeListOwner;

struct RefObj
{
    const char *text;
    FreeListOwner *manager;
    RefObj *lowerCase;
    int refCount;
    unsigned flags;
    unsigned length;
    void FUN_009802B0();

    __forceinline bool DropReference()
    {
        int *count = &refCount;
        return --*count == 0;
    }
};

struct ScaleformStringRef
{
    RefObj *node;
};

#include <GASGlobalContext.h>

bool __fastcall FUN_0097EAA0(M298 *, void *, const ScaleformStringRef &, unsigned char *, bool);

struct GFxASCharacter
{
#define SLOT(n) virtual void vf##n();
    SLOT(00)
    SLOT(04)
    SLOT(08)
    SLOT(0C) SLOT(10) SLOT(14) SLOT(18) SLOT(1C) SLOT(20) SLOT(24) SLOT(28) SLOT(2C) SLOT(30) SLOT(34) SLOT(38) SLOT(3C)
        SLOT(40) SLOT(44) SLOT(48) SLOT(4C) SLOT(50) SLOT(54) SLOT(58) SLOT(5C) SLOT(60) SLOT(64) SLOT(68) SLOT(6C)
            SLOT(70) SLOT(74) SLOT(78) SLOT(7C) SLOT(80) SLOT(84) SLOT(88) SLOT(8C) SLOT(90) SLOT(94) SLOT(98) SLOT(9C)
                SLOT(A0) SLOT(A4)
#undef SLOT
                    virtual GASGlobalContext *FUN_0097BA10();
    int FUN_0097ED00(const ScaleformStringRef &key);
};

struct RefHolder
{
    RefObj *node;
};

bool FUN_0097BA20(const ScaleformStringRef &key, RefHolder *normalized);

// Returns the standard member index for a property name, or -1 if lookup fails.
// From src/ThirdParty_Scaleform/0x0097ED00_FUN_0097ED00.cpp
// FUNCTION: 0x0097ED00
int GFxASCharacter::FUN_0097ED00(const ScaleformStringRef &key)
{
    unsigned char member = 0xff;
    const ScaleformStringRef &initial = *(const ScaleformStringRef *)&FUN_0097BA10()->m10;
    RefObj *retained = initial.node;
    ++retained->refCount;
    RefHolder normalized = {retained};
    bool found = FUN_0097BA20(key, &normalized);
    RefObj *node = normalized.node;
    if (found)
    {
        GASGlobalContext *context = FUN_0097BA10();
        FUN_0097EAA0(&context->m298, &member, key, &member, node->length == 0);
    }
    bool last = node->DropReference();
    int value = static_cast<signed char>(member);
    if (last)
        node->FUN_009802B0();
    return value;
}

struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &);
};
struct Key
{
    unsigned flags;
    unsigned hash;
    short value;
    short pad;
    int last;
};
struct Input
{
    Key *key;
    Tail *tail;
};
struct Entry
{
    Key key;
    Tail tail;
    int pad;
};
struct Table
{
    int unk0;
    unsigned mask;
    int unk8;
    Entry entries[1];
};
struct FUN_0097F960_Type
{
    Table *table;
    int FUN_0097D960(Input *, unsigned);
    void FUN_0097F5A0(Input *, unsigned);
    void FUN_0097F960(Input *);
};
// Copies an input into an existing table entry, or inserts it when no entry is
// found.
// From src/ThirdParty_Scaleform/0x0097F960_FUN_0097F960.cpp
// FUNCTION: 0x0097F960
void FUN_0097F960_Type::FUN_0097F960(Input *input)
{
    Key *key = input->key;
    unsigned hash = key->hash;
    if (key->flags & 0x20000)
        hash ^= key->value;
    Table *t = table;
    if (t)
    {
        int i = FUN_0097D960(input, t->mask & hash);
        if (i >= 0)
        {
            Entry *e = &t->entries[i];
            e->key = *key;
            e->tail.FUN_00924FF0(*input->tail);
            return;
        }
    }
    FUN_0097F5A0(input, hash);
}

#include <GFxStyledText.h>

struct FormatRange
{
    unsigned start;
    unsigned length;
    GFxTextFormat *format;
};

struct FormatRanges
{
    FormatRange *data;
    unsigned size;
};

struct Words
{
    const wchar_t *data;
    unsigned size;
};

struct CurrentCharacter
{
    GFxTextFormat *format;
    volatile unsigned index;
    volatile wchar_t value;

    __forceinline void ClearFormat()
    {
        if (format)
            ((Ref *)format)->unk8->Release(format, 0);
        format = 0;
    }

    __forceinline void SetFormat(const FormatRange &range)
    {
        GFxTextFormat *next = range.format;
        if (next)
            ((Ref *)next)->unk8->AddRef(next);
        if (format)
            ((Ref *)format)->unk8->Release(format, 0);
        format = range.format;
    }
};

struct RangeCursor
{
    const FormatRanges *ranges;
    int index;

    __forceinline bool InBounds() const
    {
        const int i = index;
        return i >= 0 && static_cast<unsigned>(i) < ranges->size;
    }
};

struct State
{
    CurrentCharacter current;
    int unkC;
    RangeCursor formats;
    const Words *words;
    unsigned pos;
};

// Returns the current character and position, retaining the text format of the
// applicable range.
// From src/ThirdParty_Scaleform/0x00987910_FUN_00987910.cpp
// FUNCTION: 0x00987910
const CurrentCharacter &__fastcall FUN_00987910(State *s)
{
    const Words *words = s->words;
    if (!words || s->pos >= words->size)
    {
        s->current.value = 0;
        s->current.index = s->pos;
        s->current.ClearFormat();
        return s->current;
    }

    unsigned pos = s->pos;
    s->current.value = words->data[pos];
    s->current.index = pos;
    if (s->formats.InBounds())
    {
        const FormatRange &range = s->formats.ranges->data[s->formats.index];
        if (pos < range.start)
        {
            s->current.ClearFormat();
            return s->current;
        }
        s->current.SetFormat(range);
        return s->current;
    }

    s->current.ClearFormat();
    return s->current;
}
