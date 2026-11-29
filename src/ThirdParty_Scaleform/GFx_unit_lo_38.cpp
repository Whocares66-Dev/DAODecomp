#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"

struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
struct RefCountedStringManager
{
    int *FUN_0091FA10(int *, const char *);
};
struct Value
{
    unsigned char type;
    int pad[3];
    bool FUN_00982F20(RefCountedStringManager *);
    void FUN_00983360();
};
struct GFxSprite
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual bool f3();
    bool FUN_00967F80();
    char pad4[0x6c];
    unsigned char *unk70;
    char pad74[0xc];
    int unk80;
    char pad84[8];
    volatile short unk8C;
    char pad8e[0x36];
    RefCountedStringManager unkC4;
    char padC5[0x77];
    int unk13C;
    bool FUN_00967FC0();
};
// Determines whether the sprite is tab enabled.
// From src/ThirdParty_Scaleform/0x00967FC0_FUN_00967FC0.cpp
// FUNCTION: 0x00967FC0
bool GFxSprite::FUN_00967FC0()
{
    if (!f3())
        return false;
    union {
        unsigned short flags;
        unsigned value;
    } f;
    f.flags = unk8C;
    f.flags &= 0x60;
    if (!f.flags)
    {
        unsigned char *holder = unk70;
        if (holder)
        {
            Value v;
            v.type = 0;
            int str;
            bool result =
                ((GASObjectInterface *)(holder + 0x10))
                    ->GetMemberRaw(reinterpret_cast<GASStringContext *>(&unk13C),
                                   *reinterpret_cast<const GASString *>(unkC4.FUN_0091FA10(&str, "tabEnabled")),
                                   (GASValue *)&v);
            RefObj *ref = (RefObj *)str;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
            if (result)
            {
                bool b = v.FUN_00982F20(&unkC4);
                if (v.type >= 5)
                    v.FUN_00983360();
                return b;
            }
            if (v.type >= 5)
                v.FUN_00983360();
        }
        return FUN_00967F80() || unk80 > 0;
    }
    return f.flags == 0x60;
}

template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    float m[6];
    void SetIdentity();
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
struct GRect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x38];
    int unk38;
    char pad3c[8];
    unsigned char unk44;
    char pad45[3];
};
struct Data
{
    char pad[0x14];
    Record *unk14;
    unsigned unk18;
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual GRect *v10(GRect *, GMatrix2D *);
    virtual void v11();
    virtual bool v12(GPoint<float> *, unsigned);
    char pad4[0x44];
    GMatrix2D matrix;
    char pad60[10];
    unsigned char unk6A;
    char pad6b[0x21];
    unsigned short unk8C;
    char pad8e[10];
    Data *unk98;
    char pad9c[4];
    GFxButtonCharacter **unkA0;
    bool PointTestLocal(GPoint<float> *point, unsigned flags);
};
// Tests a point against button bounds and its active children.
// From src/ThirdParty_Scaleform/0x00970C60_FUN_00970C60.cpp
// FUNCTION: 0x00970C60
bool GFxButtonCharacter::PointTestLocal(GPoint<float> *point, unsigned flags)
{
    do
    {
        if ((unsigned char)(unk8C >> 11) & 1)
            break;
        unsigned char test = flags & 2;
        if (test && !v3())
            break;
        __declspec(align(8)) GMatrix2D m;
        union {
            GRect rect;
            GPoint<float> p;
        } local;
        if (!(unk6A & 1))
        {
            m.SetIdentity();
            GRect *r = v10(&local.rect, &m);
            if (!(point->x <= r->x2 && point->x >= r->x1 && point->y <= r->y2 && point->y >= r->y1))
                break;
            if (!(flags & 1))
                return true;
        }
        for (unsigned i = 0; i < unk98->unk18; ++i)
        {
            Record *rec = &unk98->unk14[i];
            if (rec->unk38 != 0x40000 && (rec->unk44 & 1))
            {
                GFxButtonCharacter *child = unkA0[i];
                if (child && (!test || child->v3()))
                {
                    for (int j = 0; j < 6; ++j)
                        m.m[j] = child->matrix.m[j];

                    m.TransformByInverse(&local.p, *point);
                    if (child->v12(&local.p, flags))
                        return true;
                }
            }
        }
    } while (false);
    return false;
}

struct GFxASCharacter
{
    int pad0[0x22];
    struct State
    {
        void FUN_0097F8D0(int *p);
    } state;
    void FUN_0097C210(int value);
    void CloneInternalData(void *p);
};

// Forwards a nonzero value from the supplied object, then updates the embedded
// state at +0x88.
// From src/ThirdParty_Scaleform/0x0097FA10_FUN_0097FA10.cpp
// FUNCTION: 0x0097FA10 GFxASCharacter::CloneInternalData
void GFxASCharacter::CloneInternalData(void *p)
{
    int value = *(int *)((char *)p + 0x84);
    if (value)
        FUN_0097C210(value);
    state.FUN_0097F8D0((int *)((char *)p + 0x88));
}

typedef unsigned int size_t_;
inline void *operator new(size_t_, void *p, int) throw()
{
    return p;
}
class GASCFunctionObject;
typedef void(__fastcall *HookFn)(GASCFunctionObject *, int);
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase();
    int f4;
    HookFn *f8;
    int padc;
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    GASObject(int);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
};
class GASFunctionObject : public GASObject
{
  public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject();
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    int pad[6];
    GASCFunctionObject(int);
    virtual ~GASCFunctionObject();
    int unk30;
};
struct Owner
{
    void FUN_00984200(GASCFunctionObject *);
};
struct Ctx
{
    int a;
    Owner *owner;
    int pad[4];
    int arg;
};

// Creates a GASCFunctionObject, hands it to the owner at +4, then calls its
// hook.
// From src/ThirdParty_Scaleform/0x00982560_FUN_00982560.cpp
// FUNCTION: 0x00982560
void FUN_00982560(Ctx *ctx)
{
    GASCFunctionObject *m = (GASCFunctionObject *)GMemory::Alloc(0x34);
    GASCFunctionObject *p;
    if (m)
    {
        m->f4 = 0x56471e89;
        m->f8 = (HookFn *)0x9fe1234a;
        p = new (m, 0) GASCFunctionObject(ctx->arg);
    }
    else
    {
        p = 0;
    }
    ctx->owner->FUN_00984200(p);
    if (p)
        p->f8[1](p, 0);
}
