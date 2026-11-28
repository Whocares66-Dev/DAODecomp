#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009CAB10_GASImeCtorFunction_GASImeCtorFunction.cpp
struct Args;
typedef void (*NativeFunction)(Args *);

struct Ctx;
GASValue *__fastcall FUN_00982C30(GASValue *, void *, NativeFunction);
void __fastcall FUN_009202F0(GASObjectInterface *, void *, Ctx *, const char *, GASValue *, unsigned char *);

struct RefObj
{
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct MemberWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual bool vf12(Ctx *, RefObj **, GASValue *, unsigned char *);
};

struct StringManager
{
    RefObj *FUN_00980310(const char *, int, unsigned);
};

struct Ctx
{
    GASGlobalContext *global;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
};
class GASFunctionObject : public GASObject
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void vf15();
    int pad18[6];
};

class GASCFunctionObject : public GASFunctionObject
{
  public:
    explicit GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

class GASImeCtorFunction : public GASCFunctionObject
{
  public:
    explicit GASImeCtorFunction(Ctx *) throw();
    virtual ~GASImeCtorFunction() throw()
    {
    }
};

void FUN_0099CDA0(Args *);
void FUN_009A4920(Ctx *, GASObjectInterface *);

struct MethodEntry
{
    const char *name;
    NativeFunction fn;
};
struct ConstantEntry
{
    const char *name;
    int value;
};
extern MethodEntry DAT_00B549F0[];
extern ConstantEntry DAT_00B549A8[];

// FUNCTION: 0x009CAB10
GASImeCtorFunction::GASImeCtorFunction(Ctx *ctx) throw() : GASCFunctionObject(FUN_0099CDA0)
{
    Ctx *saved = ctx;
    GASObjectInterface *obj = this;
    FUN_009A4920(ctx, obj);

    for (int i = 0; DAT_00B549F0[i].name; ++i)
    {
        unsigned char flags = 7;
        typedef void(__thiscall * Setter)(GASObjectInterface *, Ctx *, const char *, GASValue *, unsigned char *);
        GASValue value;
        typedef GASValue *(__thiscall * Constructor)(GASValue *, NativeFunction);
        ((Setter)FUN_009202F0)(obj, saved, DAT_00B549F0[i].name,
                               ((Constructor)FUN_00982C30)(&value, DAT_00B549F0[i].fn), &flags);
        if (value.type >= 5)
            value.FUN_00983360();
    }

    for (int i = 0; DAT_00B549A8[i].name; ++i)
    {
        const char *name = DAT_00B549A8[i].name;
        unsigned char flags = 7;
        GASValue value;
        value.type = 4;
        M10 *manager = &saved->global->m10;
        value.data0 = DAT_00B549A8[i].value;

        RefObj *ref = ((StringManager *)((char *)manager + 0x22c))->FUN_00980310(name, (int)strlen(name), 0);
        ++ref->refs;
        // vf12 is slot 0x30 in the verified header. This caller supplies the
        // setter arguments missing from that header's provisional signature.
        reinterpret_cast<MemberWriter *>(obj)->vf12(saved, &ref, &value, &flags);
        RefObj *node = ref;
        if (--node->refs == 0)
            node->FUN_009802B0();
        if (value.type >= 5)
            value.FUN_00983360();
    }
}
