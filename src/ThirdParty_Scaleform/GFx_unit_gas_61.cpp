// From src/ThirdParty_Scaleform/0x009B9CE0_FUN_009B9CE0.cpp
#include "GASGlobalContext.h"
#include "GASObjectInterface.h"
#include <windows.h>
// Both published headers provide a base definition; isolate the standalone one.
namespace RefCountDeclarations
{
#include "GRefCountBaseImpl.h"
}

struct RefCountOps
{
    void(__thiscall *add)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

struct Ptr
{
    GRefCountBaseImpl *p;

    Ptr() throw()
    {
    }
    __forceinline Ptr &Init(GASGlobalContext *, unsigned) throw();
    __forceinline operator GRefCountBaseImpl *() const throw()
    {
        return p;
    }
    ~Ptr() throw()
    {
        if (p)
            p->Release();
    }
};

struct Value
{
    unsigned char type;
    unsigned char unk1;
    unsigned short unk2;
    int data[3];
    void FUN_00983360();
};

struct Context
{
    GASGlobalContext *data;
    unsigned char flag;
};

struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};

struct Table
{
    void FUN_00928250(void *);
};

Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);

__forceinline Ptr &Ptr::Init(GASGlobalContext *env, unsigned key) throw()
{
    return *((Ptr * (__thiscall *)(GASGlobalContext *, Ptr *, unsigned)) FUN_00939640)(env, this, key);
}

namespace Stub
{
void NoOp();
}

struct AllocationHeader
{
    int unk0;
    int magic1;
    int magic2;
};

__forceinline void *Allocate(unsigned size)
{
    void *p = GMemory::Alloc(size);
    if (p)
    {
        ((AllocationHeader *)p)->magic1 = 0x56471e89;
        ((AllocationHeader *)p)->magic2 = 0x9fe1234a;
    }
    return p;
}

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    virtual ~GASObject() throw();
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
    int pad18[6];
    virtual ~GASFunctionObject() throw();
};

class GASCFunctionObject : public GASFunctionObject
{
  public:
    int *unk30;
    GASCFunctionObject(int *) throw();
    virtual ~GASCFunctionObject() throw();
};

class GASSoundCtorFunction : public GASCFunctionObject
{
  public:
    void operator delete(void *) throw()
    {
    }
    void *operator new(unsigned size) throw()
    {
        return Allocate(size);
    }
    GASSoundCtorFunction() throw() : GASCFunctionObject((int *)Stub::NoOp)
    {
    }
    virtual ~GASSoundCtorFunction() throw()
    {
    }
};

class GASSoundProto : public GASObject
{
  public:
    int pad18[15];
    void operator delete(void *) throw()
    {
    }
    void *operator new(unsigned size) throw()
    {
        return Allocate(size);
    }
    GASSoundProto(int *, int, int) throw();
};

struct Params
{
    int *type;
    GRefCountBaseImpl **obj;
};

// Creates the Sound constructor and prototype and registers them in the global
// context.
// FUNCTION: 0x009B9CE0
int *FUN_009B9CE0(Unknown980BD0 *__restrict target, GASGlobalContext *volatile input)
{
    int type;
    GRefCountBaseImpl *tmp;
    struct Frame
    {
        Context context;
        Params params;
        GASValue helper;
    } f;
    Context &context = f.context;
    GASGlobalContext *__restrict env = input;
    context.data = env;
    context.flag = 8;

    target->FUN_00980BD0((int)new GASSoundCtorFunction, 0);
    GASSoundProto *proto =
        new GASSoundProto((int *)&context, (int)(GRefCountBaseImpl *)Ptr().Init(env, 1), (int)target);

    GRefCountBaseImpl *obj = proto;
    if (obj)
        obj->AddRef();
    {
        tmp = obj;
        type = 8;
        f.params.type = &type;
        f.params.obj = &tmp;
        ((Table *)&env->m270)->FUN_00928250(&f.params);
        if (tmp)
            tmp->Release();
    }

    GASObject *global = (GASObject *)env->o290;
    __assume(global != 0);
    GASObjectInterface &slot = static_cast<GASObjectInterface &>(*global);
    unsigned char &flag = *(unsigned char *)&input;
    GASValue &helper = f.helper;
    // vf12 occupies byte offset 0x30; this caller supplies the registration
    // arguments.
    typedef void(__thiscall * Register)(GASObjectInterface *, Context *, void *, void *, unsigned char *);
    (*(Register *)(*(char **)&slot + 0x30))(
        &slot, &context, (char *)env + 0x30,
        &helper.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(*(int *volatile *)&target)),
        (flag = 0, &flag));
    if (*(unsigned char *)&helper >= 5)
        ((Value *)&helper)->FUN_00983360();
    if (obj)
        obj->Release();
    return *(int *volatile *)&target;
}
