#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <string.h>

// From src/ThirdParty_Scaleform/0x0097F7A0_FUN_0097F7A0.cpp
struct GFxLogConstants
{
    int value;
    GFxLogConstants(const GFxLogConstants &other) : value(other.value)
    {
    }
};
class __declspec(novtable) GRefCountBaseImpl
{
  public:
    void AddRef() throw();
    virtual ~GRefCountBaseImpl() throw()
    {
    }
    int pad[3];
};
template <class T> class __declspec(novtable) GFxLogBase
{
  public:
    virtual ~GFxLogBase() throw()
    {
    }
};
class __declspec(novtable) GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    int unk14, unk18, unk1C;
    int pad20[19];
    GFxCharacter(int *, GFxLogConstants) throw();
    __forceinline GFxCharacter(const GFxLogConstants &, int *) throw();
};

class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    GRefCountBaseImpl *unk74;
    int unk78, unk7C, unk80, unk84, unk88;
    unsigned short unk8C;
    unsigned char unk8E, unk8F;
    int unk90, unk94;
    GFxASCharacter(GRefCountBaseImpl *, int *, GFxLogConstants);
    virtual ~GFxASCharacter() throw();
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
static __forceinline void ConstructCharacter(GFxCharacter *target, int *parent,
                                             const GFxLogConstants &constants) throw()
{
    target->GFxCharacter::GFxCharacter(parent, constants);
}
__forceinline GFxCharacter::GFxCharacter(const GFxLogConstants &constants, int *parent) throw()
{
    ConstructCharacter(this, parent, constants);
}
// Initializes the character and its object interface.
// FUNCTION: 0x0097F7A0
GFxASCharacter::GFxASCharacter(GRefCountBaseImpl *p, int *q, GFxLogConstants flags)
    : GFxCharacter(flags, q), GASObjectInterface()
{
    if (p)
        p->AddRef();
    unk74 = p;
    unk78 = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    _ReadWriteBarrier();
    unk8E = 0;
    unk8F = 0;
    unk90 = 0;
    unk94 = 0;
    unk7C = 0;
    unk1C = 0;
    unk8C = 0x5011;
}

// From src/ThirdParty_Scaleform/0x009825D0_FUN_009825D0.cpp
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct GASEnv
{
    unsigned *unk0;
};
struct RefObj
{
    int unk0, unk4, unk8, unkC;
    void FUN_009802B0();
};
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
namespace
{
struct State
{
    int value, unk4;
    unsigned char unk8;
    void FUN_00980BD0(int value, unsigned char flag);
};
void State::FUN_00980BD0(int value, unsigned char flag)
{
    unk8 = flag;
    this->value = value;
    unk4 = 0;
}
} // namespace
void __fastcall FUN_00980BF0(State *);
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void *FUN_00982C80(int *);
};
struct GASObject
{
    void SetMemberRaw(GASEnv *, RefObj **, Value *, unsigned char *);
};
struct GASCFunctionObject
{
    int a, b, c;
    int pad[10];
    __forceinline void *operator new(unsigned size)
    {
        GASCFunctionObject *p = (GASCFunctionObject *)GMemory::Alloc(size);
        if (p)
        {
            p->b = 0x56471e89;
            p->c = 0x9fe1234a;
        }
        return p;
    }
    GASCFunctionObject(GASEnv *, int, int *) throw();
};
struct Pair
{
    const char *name;
    int *fn;
};
// Registers a null-terminated table of native functions on an object.
// FUNCTION: 0x009825D0
void __fastcall FUN_009825D0(char *self, void *, GASEnv *env, Pair *table, int arg)
{
    int i = 0;
    if (table[i].name)
    {
        GASEnv *environment = env;
        do
        {
            unsigned char flags = 1;
            GASCFunctionObject *obj = new GASCFunctionObject(environment, arg, table[i].fn);
            State state;
            state.FUN_00980BD0((int)obj, 0);
            Value val;
            val.FUN_00982C80((int *)&state);
            const char *name = table[i].name;
            unsigned **context = (unsigned **)((char *)environment->unk0 + 0x10);
            RefObj *entry = ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned))
                                 FUN_00980310)((unsigned **)((char *)context + 0x22c), name, strlen(name), 0);
            ++entry->unkC;
            ((GASObject *)(self + 0x10))->SetMemberRaw(environment, &entry, &val, &flags);
            RefObj *p = entry;
            --p->unkC;
            if (p->unkC == 0)
                p->FUN_009802B0();
            if (val.type >= 5)
                val.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (table[i].name);
    }
}
