#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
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
class GASObject
{
  public:
    virtual ~GASObject() throw();
    virtual void vf00();
    int pad[3];
    void vfunction13(void *, Entry **, GASValue *, unsigned char *) throw();
};
class GASFunctionObject : public GASObject, public GASObjectInterface
{
  public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject() throw();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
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
                ->vfunction13(context, &entry, MakeValue(value, &DAT_00B4F660[i].function), &flags);
            Release(entry);

            if (value->type >= 5)
                ((ValueRelease)FUN_00983360)(value);
            ++i;
        } while (DAT_00B4F660[i].name);
    }
}
