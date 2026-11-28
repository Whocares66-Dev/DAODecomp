#include "gfx/GRefCount.h"
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0096FF90_FUN_0096FF90.cpp
class GASEnvironment;
class GASObject;

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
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
    int pad18[6];
    GASObject(int) throw();
    void vfunction16(GASEnvironment *, GASObject *);
};

struct GASRefVTable
{
    void(__thiscall *AddRef)(GASObject *);
    void(__fastcall *Release)(GASObject *, int);
};

struct GFxASCharacter
{
    int *FUN_00419080();

    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual char *vf5c();
};

GASObject **__fastcall FUN_00939640(void *, void *, GASObject **, int);

struct CounterPtr
{
    int *counter;

    __forceinline CounterPtr() : counter(0)
    {
    }

    __forceinline GFxASCharacter *Set(GFxASCharacter *character)
    {
        int *next = character ? character->FUN_00419080() : 0;
        if (character)
        {
            int *old = counter;
            if (old && --*old == 0)
                GMemory::Free(old);
        }
        counter = next;
        return character;
    }
};

class GASButtonObject : public GASObject
{
  public:
    CounterPtr unk30;
    GFxASCharacter *unk34;

    GASButtonObject(GASGlobalContext *, GFxASCharacter *) throw();
};

// Binds the button character and installs its ActionScript prototype.
// FUNCTION: 0x0096FF90
GASButtonObject::GASButtonObject(GASGlobalContext *context, GFxASCharacter *volatile input) throw() : GASObject(0)
{
    GFxASCharacter *character = input;
    unk34 = character;
    GFxASCharacter *saved = unk30.Set(character);
    char *env = saved->vf5c();

    // The prototype lookup reuses the character argument's stack slot.
    GASObject **prototype = ((GASObject * *(__thiscall *)(GASGlobalContext *, GASObject **, int))
                                 FUN_00939640)(context, (GASObject **)&input, 9);
    GASObjectInterface *iface = this;
    reinterpret_cast<GASObject *>(iface)->GASObject::vfunction16((GASEnvironment *)(env + 0x78), *prototype);

    GASObject *ref = (GASObject *)input;
    if (ref)
    {
        GASRefVTable *refs = *(GASRefVTable **)((char *)ref + 8);
        refs->Release(ref, 0);
    }
}
