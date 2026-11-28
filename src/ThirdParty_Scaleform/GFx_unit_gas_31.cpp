// From src/ThirdParty_Scaleform/0x009A2CC0_FUN_009A2CC0.cpp
#include "GRefCountBaseImpl.h"
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
#include <new>
// This header also declares a smaller, unrelated environment view.
namespace ObjectInterfaceDeclarations
{
#include "GASObjectInterface.h"
}
using ObjectInterfaceDeclarations::GASObjectInterface;
using ObjectInterfaceDeclarations::GASValue;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
int **__fastcall FUN_0090F280(int **);
struct GString
{
    int *p;
    GString() throw()
    {
        FUN_0090F280(&p);
    }
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    GString unk10, unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    short unk24, unk26;
    char unk28;
    short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        unk18 = 0;
        unk1C = 0;
        _ReadWriteBarrier();
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
    virtual ~GFxTextFormat() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C;
    int unk20, unk24;
    char unk28;
    short unk2A;
    __forceinline GFxTextParagraphFormat() throw()
        : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), unk2A(0)
    {
    }
    virtual ~GFxTextParagraphFormat() throw();
};
struct GASObject;
struct RefOps
{
    void *a;
    void(__fastcall *release)(GASObject *, int);
};
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual bool SetMember(ObjectInterfaceDeclarations::GASEnvironment *, const GASValue &, const GASValue &,
                           const ObjectInterfaceDeclarations::GASPropFlags &);
    virtual bool SetMember(ObjectInterfaceDeclarations::GASEnvironment *,
                           const ObjectInterfaceDeclarations::GASString &, const GASValue &,
                           const ObjectInterfaceDeclarations::GASPropFlags &);
    virtual bool GetMember(ObjectInterfaceDeclarations::GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(ObjectInterfaceDeclarations::GASEnvironment *,
                           const ObjectInterfaceDeclarations::GASString &, GASValue *);
    virtual bool FindMember(ObjectInterfaceDeclarations::GASStringContext *,
                            const ObjectInterfaceDeclarations::GASString &, ObjectInterfaceDeclarations::GASMember *);
    virtual bool DeleteMember(ObjectInterfaceDeclarations::GASStringContext *,
                              const ObjectInterfaceDeclarations::GASString &);
    virtual bool SetMemberFlags(ObjectInterfaceDeclarations::GASStringContext *,
                                const ObjectInterfaceDeclarations::GASString &, unsigned char);
    virtual void VisitMembers(ObjectInterfaceDeclarations::GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(ObjectInterfaceDeclarations::GASStringContext *,
                           const ObjectInterfaceDeclarations::GASString &, bool);
    virtual bool SetMemberRaw(ObjectInterfaceDeclarations::GASStringContext *,
                              const ObjectInterfaceDeclarations::GASString &, const GASValue &,
                              const ObjectInterfaceDeclarations::GASPropFlags &);
    virtual bool GetMemberRaw(ObjectInterfaceDeclarations::GASStringContext *,
                              const ObjectInterfaceDeclarations::GASString &, GASValue *);
    virtual void vf15();
    char pad18[0x18];
    GASObject(int) throw();
    void FUN_00920440(GASEnvironment *, GASObject *);
    void FUN_009202F0(GASEnvironment *, const char *, void *, void *);
};
struct Context
{
    char pad[0x294];
    char unk294;
};
struct EnvOwner
{
    char pad[0x78];
    Context *context;
    unsigned char version;
};
struct Ptr
{
    GASObject *p;
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
class GASTextFormatObject : public GASObject
{
  public:
    virtual bool SetMember(ObjectInterfaceDeclarations::GASEnvironment *,
                           const ObjectInterfaceDeclarations::GASString &, const GASValue &,
                           const ObjectInterfaceDeclarations::GASPropFlags &);
    GFxTextFormat format;
    GFxTextParagraphFormat paragraph;
    GASTextFormatObject(EnvOwner *) throw();
    virtual ~GASTextFormatObject() throw();
};
// Constructs a text format object and registers its properties.
// FUNCTION: 0x009A2CC0
GASTextFormatObject::GASTextFormatObject(EnvOwner *owner) throw() : GASObject(0)
{
    GASEnvironment *env = reinterpret_cast<GASEnvironment *>(&owner->context);
    Ptr ptr;
    ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)((*reinterpret_cast<Context **>(env)), &ptr, 0x20);
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(env, ptr.p);
    if (ptr.p)
        ptr.p->Release();
    GASValue value;
    unsigned char flags;
#define PROP(s)                                                                                                        \
    flags = 2;                                                                                                         \
    value.type = 1;                                                                                                    \
    ((GASObject *)((char *)this + 0x10))->FUN_009202F0(env, s, &value, &flags);                                        \
    if (value.type >= 5)                                                                                               \
        value.FUN_00983360();
    PROP("align")
    PROP("blockIndent")
    PROP("bold")
    PROP("bullet") PROP("color") PROP("font") PROP("indent") PROP("italic") PROP("leading") PROP("leftMargin")
        PROP("rightMargin") PROP("size") PROP("tabStops") PROP("target") PROP("underline") PROP("url")
#undef PROP
#define PROP(s)                                                                                                        \
    *(unsigned char *)&owner = 2;                                                                                      \
    value.type = 1;                                                                                                    \
    ((GASObject *)((char *)this + 0x10))->FUN_009202F0(env, s, &value, (unsigned char *)&owner);                       \
    if (value.type >= 5)                                                                                               \
        value.FUN_00983360();
            if (owner->version >= 8)
    {
        PROP("kerning") PROP("letterSpacing")
    }
    if ((*reinterpret_cast<Context **>(env))->unk294 == 1)
    {
        PROP("alpha")
    }
}
