namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct PageTable
{
    unsigned size;
    int unk4, unk8;
    unsigned char **pages;
};
struct Reader
{
    PageTable *object;
    unsigned GetByte(unsigned) const;
    unsigned FUN_0095DEE0(unsigned, unsigned *);
    __forceinline unsigned char byte(unsigned n) const
    {
        return object->pages[n >> 12][n & 4095];
    }
    __forceinline unsigned short word(unsigned n) const
    {
        return (unsigned short)(byte(n) | (byte(n + 1) << 8));
    }
};
struct Data
{
    int pad0[4];
    Reader reader;
    unsigned unk14, unk18, unk1c, unk20, unk24, unk28;
    unsigned char *unk2c;
    unsigned unk30, unk34;
    float unk38, unk3c, unk40;
    unsigned FUN_00961180(unsigned pos);
};
// Reads a string and its associated records from paged data.
// From src/ThirdParty_Scaleform/0x00961180_FUN_00961180.cpp
// FUNCTION: 0x00961180
unsigned Data::FUN_00961180(unsigned pos)
{
    Reader *r = &reader;
    if (r->object->size < pos + 15)
        return 0;
    unsigned len = 0;
    if (((unsigned char **volatile &)r->object->pages)[pos >> 12][pos & 4095])
    {
        PageTable *table = r->object;
        unsigned char **pages = table->pages;
        unsigned n = pos;
        do
        {
            ++len;
            ++n;
        } while (pages[n >> 12][n & 4095]);
    }
    unsigned size = len + 1;
    unk24 = 0;
    if (size > unk28)
    {
        if (unk2c)
            GMemory::Free(unk2c);
        unk28 = size;
        unk2c = size ? (unsigned char *)GMemory::Alloc(size) : 0;
    }
    unk24 = size;
    for (unsigned i = 0; i < unk24; ++i)
        unk2c[i] = r->byte(pos + i);
    unsigned n = unk24 + pos;
    unk30 = r->word(n);
    n += 2;
    unk34 = r->word(n);
    n += 2;
    unk38 = (float)(short)r->word(n);
    n += 2;
    unk3c = (float)(short)r->word(n);
    n += 2;
    unk40 = (float)(short)r->word(n);
    n += 2;
    unsigned count = r->GetByte(n);
    unk14 = count;
    n += 4;
    unsigned &offset = n;
    offset = offset + r->GetByte(offset) + 4;
    unk18 = offset;
    unsigned v = unk18 + count * 8;
    v += r->FUN_0095DEE0(v, &unk1c);
    unk20 = v;
    return unk1c * 6 - pos + v;
}

namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
float FUN_00915B20(float);
float FUN_00920110(float);
struct State;
bool __fastcall FUN_009DB930(State *);
void __fastcall FUN_009DB760(void *);
struct GFxDrawingContext;
struct RefVtbl
{
    void *unk0;
    void(__fastcall *Release)(GFxDrawingContext *, int);
};
struct Object
{
    unsigned char FUN_009DB870(float, int, unsigned char, unsigned, unsigned, unsigned, float);
};
struct GFxDrawingContext : Object
{
    int unk0;
    int unk4;
    RefVtbl *unk8;
    char padC[0x84];
    GFxDrawingContext() throw();
    void FUN_009DB990(float, int, bool, unsigned, unsigned, unsigned, float);
};
inline void *operator new(unsigned, void *p) throw()
{
    return p;
}
struct GFxSprite
{
    char pad[0x1b4];
    GFxDrawingContext *unk1B4;
    void FUN_00966B30(bool);
    void FUN_009690A0(float, int, bool, unsigned, unsigned, unsigned, float);
};
// Sets or clears the drawing context line style.
// From src/ThirdParty_Scaleform/0x009690A0_FUN_009690A0.cpp
// FUNCTION: 0x009690A0
void GFxSprite::FUN_009690A0(float width, int color, bool hint, unsigned scale, unsigned cap, unsigned join,
                             float miter)
{
    if (!unk1B4)
    {
        void *mem = GMemory::Alloc(0x90);
        GFxDrawingContext *p;
        if (mem)
        {
            ((GFxDrawingContext *)mem)->unk4 = 0x56471e89;
            ((GFxDrawingContext *)mem)->unk8 = (RefVtbl *)0x9fe1234a;
            p = new (mem) GFxDrawingContext;
        }
        else
            p = 0;
        if (unk1B4)
            unk1B4->unk8->Release(unk1B4, 0);
        unk1B4 = p;
    }
    if (color & 0xff000000)
    {
        if (width <= 0.0f)
            width = FUN_00915B20(1.0f);
        GFxDrawingContext *p = unk1B4;
        width = FUN_00920110(width);
        if (!((Object *)p)->FUN_009DB870(width, color, hint, scale, cap, join, miter))
        {
            FUN_00966B30(false);
            unk1B4->FUN_009DB990(width, color, hint, scale, cap, join, miter);
        }
    }
    else if (!FUN_009DB930((State *)unk1B4))
    {
        FUN_00966B30(false);
        FUN_009DB760(unk1B4);
    }
}

struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
    GMatrix2D &Prepend(const GMatrix2D &);
};
struct Rect
{
    float x1, y1, x2, y2;
};
class GFxButtonCharacter
{
  public:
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
    virtual Rect *GetBounds(Rect *, const GMatrix2D &);
    char pad[0x44];
    GMatrix2D matrix;
    char pad60[0x40];
    GFxButtonCharacter **unkA0;
    Rect *FUN_00970DE0(Rect *, const GMatrix2D &, int);
};
// Calculates the bounds of a button character's indexed child.
// From src/ThirdParty_Scaleform/0x00970DE0_FUN_00970DE0.cpp
// FUNCTION: 0x00970DE0
Rect *GFxButtonCharacter::FUN_00970DE0(Rect *out, const GMatrix2D &m, int index)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    GMatrix2D local;
    local.SetIdentity();
    if (unkA0[index])
    {
        local.a = m.a;
        local.b = m.b;
        local.c = m.c;
        local.d = m.d;
        local.e = m.e;
        local.f = m.f;
        local.Prepend(unkA0[index]->matrix);
        Rect tmp;
        Rect *r = unkA0[index]->GetBounds(&tmp, local);
        out->x1 = r->x1;
        out->y1 = r->y1;
        out->x2 = r->x2;
        out->y2 = r->y2;
    }
    return out;
}

struct EventKey
{
    int type, data;
    unsigned short key;
    unsigned char mod;
    signed char code;
    unsigned char flag;
};
struct Ref
{
    void *pad[2];
    struct RefV *vt;
};
struct RefV
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct State
{
    int *p;
};
struct GASValue
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int data0, data1, data2;
    GASValue *FUN_00983020(State *, unsigned);
    void FUN_00983360();
};
struct RefObj
{
    int name;
    int pad[2];
    int refs;
    int pad2;
    unsigned count;
    void FUN_009802B0();
};
struct ScaleformTable
{
    char pad[0x294];
    char mode;
};
struct GFxHolder;
struct Holder
{
    void Run(short, int, int);
};
struct Context
{
    char pad[0x9d0];
    Holder *holder;
};
Context *__fastcall FUN_00930D10(GFxHolder *);
RefObj **__fastcall FUN_00930FB0(EventKey *, void *, RefObj **, ScaleformTable **);
void __fastcall FUN_00980BF0(State *);
void FUN_00933C70(GFxHolder *, const char *, ...);
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
void FUN_009351F0(GASValue *, void *, void *, GFxHolder *);
struct GFxHolder
{
    char pad[8];
    int *top;
    int *base;
    char pad10[12];
    int index;
    char pad20[0x54];
    Ref *ref;
    ScaleformTable *table;
    bool GetFlag();
    void FUN_00926F20(GASValue *);
    void FUN_00936CD0(unsigned);
};
struct GFxASCharacter;
struct CharacterPart
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual bool f13(ScaleformTable **, RefObj **, GASValue *);
};
struct GFxASCharacter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual GFxHolder *f23();
    int pad4;
    char pad8[4];
    int padC[24];
    CharacterPart part;
    bool FUN_0097DF70(EventKey *);
    bool FUN_0097E030(GFxHolder *, EventKey *);
    bool ExecuteEvent(EventKey *);
};
// Executes the event associated with the supplied key.
// From src/ThirdParty_Scaleform/0x0097E340_FUN_0097E340.cpp
// FUNCTION: 0x0097E340
bool GFxASCharacter::ExecuteEvent(EventKey *key)
{
    GFxASCharacter *self = this;
    if (self)
        ((Ref *)self)->vt->add((Ref *)self);
    GFxHolder *holder = f23();
    Ref *ref = holder->ref;
    if (ref)
        ref->vt->add(ref);
    if (key->type == 0x40 || key->type == 0x80)
    {
        Context *c = FUN_00930D10(holder);
        if (c)
            c->holder->Run(key->key, key->mod, key->data);
    }
    int result = 0;
    GASValue temp;
    GASValue value;
    value.type = 0;
    if (FUN_0097DF70(key) && !key->flag)
    {
        FUN_0097E030(holder, key);
        result = 1;
    }
    RefObj *obj;
    FUN_00930FB0(key, &obj, &obj, &holder->table);
    if (obj->count > 0 && part.f13(&holder->table, &obj, &value) && value.type != 1)
    {
        if (holder->table->mode == 1)
        {
            unsigned count = 0;
            bool ok = true;
            if (key->flag)
            {
                value.FUN_00983020((State *)&temp, (unsigned)holder);
                if (((State *)&temp)->p &&
                    (*(int(__thiscall **)(int *))(*(int *)((State *)&temp)->p + 0x34))(((State *)&temp)->p) < 2)
                    ok = false;
                FUN_00980BF0((State *)&temp);
            }
            if (ok)
            {
                ++result;
                if (holder->GetFlag())
                {
                    GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                    FUN_00933C70(holder, "\n!!! ExecuteEvent started '%s' = %p\n", obj->name, *(int *)p);
                    FUN_00980BF0((State *)&temp);
                }
                if (key->type == 0x2000 || key->type == 0x4000 || key->type == 0x8000 || key->type == 0x10000)
                {
                    temp.type = 4;
                    temp.data0 = key->flag;
                    holder->FUN_00926F20(&temp);
                    if (temp.type >= 5)
                        temp.FUN_00983360();
                    count = 1;
                }
                if (key->code >= 0 || count > 0)
                {
                    temp.type = 4;
                    temp.data0 = key->code;
                    holder->FUN_00926F20(&temp);
                    if (temp.type >= 5)
                        temp.FUN_00983360();
                    ++count;
                }
                FUN_00934040(&value, 0, &self->part, holder, count,
                             (((char *)holder->top - (char *)holder->base) >> 4) - 32 + holder->index * 32, obj->name);
                if (count > 0)
                    ((GFxHolder *)((char *)holder + 8))->FUN_00936CD0(count);
                if (holder->GetFlag())
                {
                    GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                    FUN_00933C70(holder, "!!! ExecuteEvent finished '%s' = %p\n\n", obj->name, *(int *)p);
                    FUN_00980BF0((State *)&temp);
                }
            }
        }
        else if (!key->flag)
        {
            ++result;
            if (holder->GetFlag())
            {
                GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                FUN_00933C70(holder, "\n!!! ExecuteEvent started '%s' = %p\n", obj->name, *(int *)p);
                FUN_00980BF0((State *)&temp);
            }
            FUN_009351F0(&value, 0, &self->part, holder);
            if (holder->GetFlag())
            {
                GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                FUN_00933C70(holder, "!!! ExecuteEvent finished '%s' = %p\n\n", obj->name, *(int *)p);
                FUN_00980BF0((State *)&temp);
            }
        }
    }
    bool answer = result != 0;
    RefObj *o = obj;
    --o->refs;
    if (o->refs == 0)
        o->FUN_009802B0();
    if (value.type >= 5)
        value.FUN_00983360();
    if (ref)
        ref->vt->release(ref, 0);
    ((Ref *)self)->vt->release((Ref *)self, 0);
    return answer;
}

struct Entry
{
    unsigned flags;
    unsigned hash;
    short value;
    char pad[22];
};
struct Table
{
    unsigned count, mask;
    int pad;
    Entry entries[1];
};
struct FUN_0097DF10;
struct Iterator
{
    FUN_0097DF10 *owner;
    unsigned index;
    void FUN_0097BFC0();
};
struct FUN_0097DF10
{
    Table *table;
    Iterator *Function(Iterator *);
};
__forceinline bool Valid(Iterator &it)
{
    return it.owner && it.owner->table;
}
struct HashSet
{
    Table *table;
    void FUN_0097F2A0();
    void FUN_0097F3F0(unsigned);
    void FUN_0097F170(Entry *, unsigned);
    void FUN_0097F8D0(FUN_0097DF10 *);
};
// Clears the table and inserts every entry from the source table.
// From src/ThirdParty_Scaleform/0x0097F8D0_FUN_0097F8D0.cpp
// FUNCTION: 0x0097F8D0
void HashSet::FUN_0097F8D0(FUN_0097DF10 *source)
{
    FUN_0097F2A0();
    unsigned count;
    if (source->table && (count = source->table->count) != 0)
    {
        unsigned n = (count * 5) >> 2;
        if (!table || n >= table->count)
            FUN_0097F3F0(n);
        Iterator it;
        source->Function(&it);
        while (Valid(it))
        {
            Table *current = (Table *volatile &)it.owner->table;
            if (it.index > current->mask)
                return;
            Entry *entry = &current->entries[it.index];
            unsigned hash = entry->hash;
            if (entry->flags & 0x20000)
                hash ^= entry->value;
            FUN_0097F170(entry, hash);
            it.FUN_0097BFC0();
        }
    }
}
