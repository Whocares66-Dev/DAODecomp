#include <intrin.h>
#include <string.h>

unsigned __fastcall FUN_0097C0A0(unsigned **self, void *, unsigned **key, unsigned index);
bool __fastcall FUN_0097E140(unsigned **self, unsigned **, unsigned **key, unsigned char *value);

class GFxLog;
class GFxCharacter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual GFxCharacter *vf40();
    GFxLog *FUN_00933EA0();
    virtual GFxLog *GetLog() const;
};

// Forwards the virtual slot 0x40 result to FUN_00933EA0.

class GFxASCharacter;
class GFxCharacterX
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual GFxCharacterX *v16();
    void Fn();
    bool FUN_0092B830(GFxASCharacter *);
    int pad[688];
    int *unkAC4;
    int unkAC8;
};
class GFxASCharacter : public GFxCharacterX
{
  public:
    void FUN_0097C1C0();
};
class GMemory
{
  public:
    static void __stdcall Free(void *);
};
// Calls the base handler and clears a reference when the returned object
// accepts this character.

#pragma intrinsic(_ReadWriteBarrier)
struct Entry
{
    unsigned next, flags, value;
    short extra, pad;
    int pad2[4];
};
struct Header
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct Key
{
    unsigned flags, unk4, extra;
};
struct Table
{
    Header *header;
    unsigned Find(Key **key, unsigned index);
};
// Looks up a key in a bucket chain, comparing its tagged value and optional
// short payload.

template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
struct Out0097DB20
{
    void *unk0;
    unsigned char unk4, unk5;
    float unk8, unkC, unk10, unk14, unk18, unk1C;
};
struct This0097DB20
{
    char pad0[0x918];
    float unk918, unk91C;
    void FUN_0097DB20(Out0097DB20 *);
};
struct AnonymousThis
{
    void FUN_0097B040(GMatrix2D *);
};
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    double number;
    void FUN_00983360();
};
#pragma pack(pop)
double FUN_00920130(double);
__forceinline float minf(float a, float b)
{
    return a < b ? a : b;
}
__forceinline float maxf(float a, float b)
{
    return a < b ? b : a;
}
struct Object0097DD20
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18(int);
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual This0097DB20 *v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0(int, Value *, int);
    char pad4[0x20];
    AnonymousThis *unk24;
    void FUN_0097DD20();
};
#pragma float_control(precise, off, push)
// Updates position from the current pointer and optional bounds.

__forceinline unsigned Scan(int *p)
{
    unsigned limit = p[1], n = 0;
    int *q = p + 2;
    do
    {
        if (*q != -2)
            break;
        ++n;
        q += 8;
    } while (n <= limit);
    return n;
}
struct FUN_0097DF10
{
    int *items;
    int *Function(int *out);
};
// Finds the first occupied 32-byte entry and returns its owner and index.

struct Buffer
{
    unsigned *data;
    void FUN_0097E1A0(int value);
    void FUN_0097E300();
};

// Allocates an initial buffer or shrinks it when usage is low.

struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &other);
};
struct CopyData
{
    int a, b, c, d, e;
    Tail tail;
    CopyData *FUN_0097EC80(const CopyData &other);
};

struct RefObj
{
    int unk0, unk4, unk8, unkC;
    unsigned unk10;
    void FUN_009802B0();
};
struct Record
{
    const char *text;
    char value;
    char pad[3];
    bool flag;
};
extern Record DAT_00C19850[];
void FUN_0097E1A0();
void FUN_0097EB00();
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
struct Pair
{
    RefObj **first;
    char *second;
};
__forceinline void Release(RefObj *p)
{
    --p->unkC;
    if (p->unkC == 0)
        p->FUN_009802B0();
}
__forceinline RefObj *MakeEntry(unsigned **strings, const char *text, int length, unsigned flags)
{
    return ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(strings, text, length,
                                                                                              flags);
}
// Populates a table from the built-in string records.

struct FUN_0097F560Storage
{
    unsigned size;
    unsigned capacity;
};
struct FUN_0097F560Owner
{
    FUN_0097F560Storage *storage;
    void FUN_0097F3F0(int value);
    void FUN_0097F560();
};
// Checks whether the buffer should be allocated or resized.

// From src/ThirdParty_Scaleform/0x0097C0A0_FUN_0097C0A0.cpp
// FUNCTION: 0x0097C0A0
unsigned __fastcall FUN_0097C0A0(unsigned **self, void *, unsigned **key, unsigned index)
{
    unsigned *table = *self;
    unsigned result = index;
    unsigned *entry = table + 2 + result * 3;
    if (entry[0] != (unsigned)-2 && ((*(unsigned *)(entry[1] + 0x10) & table[1]) == index))
    {
        while (((*(unsigned *)(entry[1] + 0x10) & table[1]) != index) || ((unsigned *)entry[1] != *key))
        {
            result = entry[0];
            if (result == (unsigned)-1)
                return (unsigned)-1;
            entry = table + 2 + result * 3;
        }
        return result;
    }
    return (unsigned)-1;
}

// From src/ThirdParty_Scaleform/0x0097C1B0_FUN_0097C1B0.cpp
// FUNCTION: 0x0097C1B0
GFxLog *GFxCharacter::GetLog() const
{
    return ((GFxCharacter *)this)->vf40()->FUN_00933EA0();
}

// From src/ThirdParty_Scaleform/0x0097D960_FUN_0097D960.cpp
// FUNCTION: 0x0097D960
unsigned Table::Find(Key **key, unsigned index)
{
    unsigned result = index;
    Header *data = header;
    Entry *entry = data->entries + index;
    if (entry->next != 0xfffffffe)
    {
        unsigned mask = data->mask;
        unsigned value = entry->value;
        if ((entry->flags & 0x20000) != 0)
            value ^= (int)entry->extra;
        if ((value & mask) == index)
        {
            for (;;)
            {
                value = entry->value;
                if ((entry->flags & 0x20000) != 0)
                    value ^= (int)entry->extra;
                _ReadWriteBarrier();
                if ((value & mask) == index && entry->flags == (*key)->flags &&
                    ((entry->flags & 0x20000) == 0 || entry->extra == (short)(*key)->extra))
                    return result;
                result = entry->next;
                if (result == 0xffffffff)
                    break;
                entry = data->entries + result;
            }
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0097DD20_FUN_0097DD20.cpp
// FUNCTION: 0x0097DD20
void Object0097DD20::FUN_0097DD20()
{
    Out0097DB20 data;
    data.unkC = 0;
    data.unk8 = 0;
    data.unk14 = 0;
    data.unk10 = 0;
    data.unk1C = 0;
    data.unk0 = 0;
    data.unk18 = 0;
    data.unk4 = 0;
    data.unk5 = 0;
    This0097DB20 *p = v40();
    p->FUN_0097DB20(&data);
    if (this == data.unk0)
    {
        GPoint<float> in;
        GPoint<float> out;
        union {
            GMatrix2D t;
            Value v;
            Value w;
        };
        {
            in.x = p->unk918;
            in.y = p->unk91C;
            GMatrix2D m;
            m.SetIdentity();
            AnonymousThis *parent = unk24;
            if (parent)
            {
                t.SetIdentity();
                parent->FUN_0097B040(&t);
                m.a = t.a;
                m.b = t.b;
                m.c = t.c;
                m.d = t.d;
                m.e = t.e;
                m.f = t.f;
            }
            m.TransformByInverse(&out, in);
        }

        if (data.unk5)
        {
            out.x = (volatile float &)data.unk18 + out.x;
            out.y = (volatile float &)data.unk1C + out.y;
            out.x = maxf(minf(out.x, data.unk10), data.unk8);
            out.y = maxf(minf(out.y, data.unk14), data.unkC);
        }
        else
        {
            out.x = (volatile float &)data.unk18 + out.x;
            out.y = (volatile float &)data.unk1C + out.y;
        }
        v18(0);
        {
            v.type = 3;
            v.number = FUN_00920130(out.x);
            vF0(0, &v, 0);
            if (v.type >= 5)
                v.FUN_00983360();
        }
        {
            w.type = 3;
            w.number = FUN_00920130(out.y);
            vF0(1, &w, 0);
            if (w.type >= 5)
                w.FUN_00983360();
        }
    }
}

#pragma float_control(pop)

// From src/ThirdParty_Scaleform/0x0097DF10_FUN_0097DF10.cpp
// FUNCTION: 0x0097DF10
int *FUN_0097DF10::Function(int *out)
{
    int *p = items;
    FUN_0097DF10 *owner;
    unsigned n;
    if (!p)
    {
        owner = 0;
        n = 0;
    }
    else
    {
        n = Scan(p);
        owner = this;
    }
    out[1] = n;
    out[0] = (int)owner;
    return out;
}

// From src/ThirdParty_Scaleform/0x0097E300_FUN_0097E300.cpp
// FUNCTION: 0x0097E300
void Buffer::FUN_0097E300()
{
    unsigned *p = data;
    if (p == 0)
    {
        FUN_0097E1A0(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U)
    {
        FUN_0097E1A0(((volatile unsigned *)p)[1] * 2 + 2);
    }
}

// From src/ThirdParty_Scaleform/0x0097EAA0_FUN_0097EAA0.cpp
// FUNCTION: 0x0097EAA0
bool __fastcall FUN_0097EAA0(unsigned **self, void *, unsigned **key, unsigned char *value, bool flag)
{
    if (flag)
    {
        unsigned *data = *self;
        if (data)
        {
            unsigned hash = (*key)[4] & data[1];
            int index = FUN_0097C0A0(self, (void *)hash, key, hash);
            if (index >= 0)
            {
                unsigned char *entry = (unsigned char *)(data + index * 3 + 3);
                if (entry)
                {
                    if (value)
                        *value = entry[4];
                    return true;
                }
            }
        }
        return false;
    }
    return FUN_0097E140(self, key, key, value);
}

// From src/ThirdParty_Scaleform/0x0097EC80_FUN_0097EC80.cpp
// FUNCTION: 0x0097EC80
CopyData *CopyData::FUN_0097EC80(const CopyData &other)
{
    a = other.a;
    b = other.b;
    c = other.c;
    d = other.d;
    e = other.e;
    Tail *p = &tail;
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->FUN_00924FF0(other.tail);
    return this;
}

// From src/ThirdParty_Scaleform/0x0097F310_FUN_0097F310.cpp
// FUNCTION: 0x0097F310
void FUN_0097F310(char *arg)
{
    unsigned **strings = (unsigned **)(arg + 0x23c);
    unsigned **table = (unsigned **)(arg + 0x298);
    if (!*table || **table <= 0x83)
        ((void(__thiscall *)(unsigned **, unsigned))FUN_0097E1A0)(table, 0x83);
    Record *rec = DAT_00C19850;
    if (rec->text)
    {
        RefObj *entry;
        Pair pair = {&entry, (char *)&arg};
        do
        {
            entry = MakeEntry(strings, rec->text, strlen(rec->text), (rec->flag ? 0x10000000 : 0) | 0x20000000);
            ++entry->unkC;
            *(char *)&arg = rec->value;
            ((void(__thiscall *)(unsigned **, Pair *, unsigned))FUN_0097EB00)(table, &pair, entry->unk10);
            Release(entry);
            ++rec;
        } while (rec->text);
    }
}

// From src/ThirdParty_Scaleform/0x0097F560_FUN_0097F560.cpp
// FUNCTION: 0x0097F560
void FUN_0097F560Owner::FUN_0097F560()
{
    FUN_0097F560Storage *p = storage;
    if (p == 0)
    {
        FUN_0097F3F0(8);
        return;
    }
    if (p[0].size * 5U > p[0].capacity * 4U + 4U)
    {
        FUN_0097F3F0(((volatile unsigned *)&p[0])[1] * 2 + 2);
    }
}
