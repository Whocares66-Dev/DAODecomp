#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    int data;
    int extra1, extra2;
    void FUN_00983360();
};
struct Entry
{
    const char *name;
    int value;
};
extern Entry DAT_00B518A0[];
struct Manager
{
    int pad[0x22c / 4];
    unsigned *table;
};
struct Context
{
    int pad[4];
    Manager manager;
};
struct Environment
{
    Context *context;
};
struct Table
{
    RefObj *FUN_00980310(const char *, int, unsigned);
};
__forceinline RefObj *Find(Manager *manager, const char *name)
{
    return ((Table *)&manager->table)->FUN_00980310(name, strlen(name), 0);
}
void FUN_009B8740();
class GASObject
{
  public:
    virtual ~GASObject() throw();
    int pad[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface
{
  public:
    ~GASFunctionObject() throw();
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
    int pad[6];
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    ~GASCFunctionObject() throw();
    GASCFunctionObject(int *);
};
class GASArrayCtorFunction : public GASCFunctionObject
{
  public:
    GASArrayCtorFunction(Environment *) throw();
    virtual ~GASArrayCtorFunction() throw()
    {
    }
    virtual void vf12();
};
// Initializes array constructor properties from the static table.
// FUNCTION: 0x009B8E70
GASArrayCtorFunction::GASArrayCtorFunction(Environment *env) throw() : GASCFunctionObject((int *)FUN_009B8740)
{
    unsigned i = 0;
    if (DAT_00B518A0[i].name)
    {
        Environment *context = env;
        do
        {
            unsigned char flags = 3;
            Value value;
            value.data = DAT_00B518A0[i].value;
            value.type = 4;
            const char *name = DAT_00B518A0[i].name;
            RefObj *ref = Find(&context->context->manager, name);
            ++ref->refs;
            typedef void(__thiscall * SetMember)(GASObjectInterface *, Environment *, RefObj **, Value *,
                                                 unsigned char *);
            GASObjectInterface *object = this;
            reinterpret_cast<SetMember>((*reinterpret_cast<void ***>(object))[12])(object, context, &ref, &value,
                                                                                   &flags);
            RefObj *released = ref;
            --released->refs;
            int *count = &released->refs;
            if (*count == 0)
                released->FUN_009802B0();
            if (value.type >= 5)
                value.FUN_00983360();
            ++i;
        } while (DAT_00B518A0[i].name);
    }
}
