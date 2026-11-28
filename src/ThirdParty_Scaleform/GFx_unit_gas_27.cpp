#include "GRefCountBaseImpl.h"
#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0099D600_FUN_0099D600.cpp
struct Entry
{
    int pad[3];
    int refCount;
    void FUN_009802B0() throw();
};
class RefObj
{
  public:
    void FUN_009802B0() throw();
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    void SetMemberRaw(void *, Entry **, GASValue *, unsigned char *) throw();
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
    virtual ~GASObject() throw();
    virtual void vf00();
};
class GASFunctionObject : public GASObject
{
  public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject() throw();
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void vf15();
    int pad10[7];
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(int *) throw();
    virtual ~GASCFunctionObject() throw();
    int *field30;
};
class GASObjectCtorFunction : public GASCFunctionObject
{
  public:
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    GASObjectCtorFunction(int **);
    virtual ~GASObjectCtorFunction() throw()
    {
    }
};
Entry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned) throw();
GASValue *__fastcall FUN_00982C30(GASValue *, void *, int *) throw();
void __fastcall FUN_00983360(GASValue *, void *) throw();
typedef void(__thiscall *ValueRelease)(GASValue *) throw();
typedef GASValue *(__thiscall *ValueConstructor)(GASValue *, int *) throw();
__forceinline GASValue *MakeValue(GASValue *value, int **fn)
{
    return ((ValueConstructor)FUN_00982C30)(value, *fn);
}
__forceinline Entry *Intern(unsigned **self, const char *name)
{
    return ((Entry * (__thiscall *)(unsigned **, const char *, int, unsigned))
                FUN_00980310)((unsigned **)((char *)self + 0x22c), name, strlen(name), 0);
}
__forceinline void Release(Entry *e)
{
    --e->refCount;
    if (e->refCount == 0)
        ((RefObj *)e)->FUN_009802B0();
}
void FUN_0099CDA0();
struct Method
{
    const char *name;
    int *function;
};
extern Method DAT_00B4F660[];
// Initializes the object and installs the methods in its registration table.
// FUNCTION: 0x0099D600
GASObjectCtorFunction::GASObjectCtorFunction(int **context) : GASCFunctionObject((int *)FUN_0099CDA0)
{
    int i = 0;
    if (DAT_00B4F660[0].name)
    {
        unsigned char flags = 7;
        do
        {
            const char *name = DAT_00B4F660[i].name;
            Entry *entry = Intern((unsigned **)((char *)*context + 0x10), name);
            ++entry->refCount;

            GASValue *value;
            int storage[4];
            value = (GASValue *)storage;
            ((GASObject *)((char *)this + 0x10))
                ->SetMemberRaw(context, &entry, MakeValue(value, &DAT_00B4F660[i].function), &flags);
            ::Release(entry);

            if (value->type >= 5)
                ((ValueRelease)FUN_00983360)(value);
            ++i;
        } while (DAT_00B4F660[i].name);
    }
}
