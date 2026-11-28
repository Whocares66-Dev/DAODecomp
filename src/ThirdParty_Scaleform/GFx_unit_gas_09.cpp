#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0094E9A0_FUN_0094E9A0.cpp
template <class T> struct RefVTable
{
    void(__thiscall *add)(T *);
    void(__fastcall *release)(T *, int);
};

template <class T> struct GRefCountBase
{
    virtual ~GRefCountBase();
    int unk04;
    RefVTable<T> *table;
    int unk0C;
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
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

struct GASEnvironment;
struct GFxCharacter
{
    virtual ~GFxCharacter();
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
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual GASEnvironment *vf5C();

    int unk04;
    RefVTable<GFxCharacter> *table;
    int pad0C[24];
};

struct GFxASCharacter : GFxCharacter, GASObjectInterface
{
};

struct GFxMovieRoot;
struct ScaleformOwner
{
    GFxASCharacter *FUN_0097B360(GFxMovieRoot *);
};

struct Args
{
    GASObject *ref;
    ScaleformOwner *owner;
    int value;
};

unsigned char __cdecl FUN_009376C0(GASValue *, GASValue *, GASObjectInterface *, GASEnvironment *, const char *, void *,
                                   const char *);

struct GFxMovieRoot
{
    int pad0[9];
    GFxASCharacter *unk24;

    unsigned char FUN_0094E9A0(const char *, Args *, GASValue *, const char *, void *);
};

// Invokes the cached function with the object's interface or, as a fallback,
// the resolved character's interface.
// FUNCTION: 0x0094E9A0
unsigned char GFxMovieRoot::FUN_0094E9A0(const char *name, Args *args, GASValue *out, const char *format,
                                         void *arguments)
{
    if (unk24)
    {
        if (args->ref)
            args->ref->table->add(args->ref);
        GASObject *ref = args->ref;
        GFxASCharacter *character = 0;
        if (args->owner)
        {
            GFxASCharacter *resolved = args->owner->FUN_0097B360(this);
            if (resolved)
                resolved->table->add(resolved);
            character = resolved;
        }

        GASObjectInterface *object =
            ref ? static_cast<GASObjectInterface *>(ref) : static_cast<GASObjectInterface *>(character);
        GASEnvironment *env = unk24->vf5C();
        GASValue value;
        value.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(&args->value));
        unsigned char result = FUN_009376C0(&value, out, object, env, format, arguments, name);

        if (value.type >= 5)
            value.FUN_00983360();
        if (character)
            character->table->release(character, 0);
        if (ref)
            ref->table->release(ref, 0);
        return result;
    }
    return 0;
}
