// From src/ThirdParty_Scaleform/0x009C8FF0_FUN_009C8FF0.cpp
#include "gfx/GRefCount.h"
#include <string.h>
#include "GASGlobalContext.h"
// The interface header exposes the environment's first word as a small view.
#define GASEnvironment InterfaceEnvironmentView
#include "GASObjectInterface.h"
#undef GASEnvironment
struct InterfaceEnvironmentView
{
    char *unk0;
};
// The environment header's deallocator class is separate from the allocation
// namespace.
#include "GASEnvironment.h"
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual bool SetMember(InterfaceEnvironmentView *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(InterfaceEnvironmentView *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(InterfaceEnvironmentView *, const GASValue &, GASValue *);
    virtual bool GetMember(InterfaceEnvironmentView *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    void SetMemberRaw(GASEnvironment *, void *, void *, void *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    int pad18[6];
};
namespace GRenderer
{
class Cxform
{
    int pad[8];
};
} // namespace GRenderer
class GASColorTransformObject : public GASObject
{
  public:
    virtual bool SetMember(InterfaceEnvironmentView *, const GASString &, const GASValue &, const GASPropFlags &);
    GRenderer::Cxform cxform;
};
template <class T, class U> class GASPrototype : public T
{
  public:
    int pad50[7];
    GASPrototype(U *, GASObject *, int *) throw();
    virtual ~GASPrototype() throw();
};
class GASCFunctionObject
{
  public:
    int pad[13];
    GASCFunctionObject(GASEnvironment *, int, int *) throw();
    __forceinline static void *operator new(unsigned size) throw()
    {
        void *mem = GMemory::Alloc(size);
        if (mem)
        {
            ((int *)mem)[1] = 0x56471e89;
            ((int *)mem)[2] = 0x9fe1234a;
        }
        return mem;
    }
};
struct Unknown980BD0
{
    int pad[3];
    void FUN_00980BD0(int, unsigned char);
};
struct FunctionState
{
    int pad[3];
};
void __fastcall FUN_00980BF0(FunctionState *);
struct InterfaceList
{
    void *data;
    void FUN_00924580(int);
};
// Frees the interface list and drops both constructor references.
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    InterfaceList *p = (InterfaceList *)pad50[6];
    if (p)
    {
        p->FUN_00924580(0);
        if (p->data)
            GMemory::Free(p->data);
        GMemory::Free(p);
    }
    FUN_00980BF0((FunctionState *)&pad50[3]);
    FUN_00980BF0((FunctionState *)&pad50[0]);
}
struct GASStringNode
{
    int pad[3];
    int refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};
GASStringNode *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
__forceinline GASStringNode *Intern(unsigned **self, const char *key, int length, unsigned flags)
{
    return ((GASStringNode * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(self, key, length,
                                                                                                     flags);
}
__forceinline GASStringNode *InternLiteral(GASGlobalContext *global, const char *key)
{
    char *manager = (char *)global + 0x10;
    return ((GASStringNode * (__thiscall *)(unsigned **, const char *, int, unsigned))
                FUN_00980310)((unsigned **)(manager + 0x22c), key, strlen(key), 0);
}
struct Method
{
    const char *name;
    int *fn;
};
extern Method DAT_00B5423C[];
class GASColorTransformProto : public GASPrototype<GASColorTransformObject, GASEnvironment>
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    GASColorTransformProto(GASEnvironment *, GASObject *, int *) throw();
    virtual ~GASColorTransformProto() throw()
    {
    }
};
// Initializes the color transform prototype and its property names.
// FUNCTION: 0x009C8FF0
GASColorTransformProto::GASColorTransformProto(GASEnvironment *env, GASObject *obj, int *value) throw()
    : GASPrototype<GASColorTransformObject, GASEnvironment>(env, obj, value)
{
    int i = 0;
    for (; DAT_00B5423C[i].name; ++i)
    {
        unsigned char flags = 6;
        GASCFunctionObject *function = new GASCFunctionObject(env, (int)obj, DAT_00B5423C[i].fn);
        Unknown980BD0 state;
        state.FUN_00980BD0((int)function, 0);
        GASValue v;
        v.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(&state));
        GASStringNode *e =
            InternLiteral(reinterpret_cast<GASGlobalContext *>(reinterpret_cast<InterfaceEnvironmentView *>(env)->unk0),
                          DAT_00B5423C[i].name);
        ++e->refs;
        ((GASObject *)((char *)this + 0x10))->GASObject::SetMemberRaw(env, &e, &v, &flags);
        e->Release();
        if (v.type >= 5)
            v.FUN_00983360();
        FUN_00980BF0((FunctionState *)&state);
    }
#define PROP(n, name)                                                                                                  \
    unsigned char flags##n = 2;                                                                                        \
    GASValue v##n;                                                                                                     \
    v##n.type = 4;                                                                                                     \
    v##n.data0 = 0;                                                                                                    \
    GASStringNode *e##n = InternLiteral(                                                                               \
        reinterpret_cast<GASGlobalContext *>(reinterpret_cast<InterfaceEnvironmentView *>(env)->unk0), name);          \
    ++e##n->refs;                                                                                                      \
    ((GASObject *)((char *)this + 0x10))->GASObject::SetMemberRaw(env, &e##n, &v##n, &flags##n);                       \
    e##n->Release();                                                                                                   \
    if (v##n.type >= 5)                                                                                                \
        v##n.FUN_00983360();
    PROP(0, "redMultiplier");
    PROP(1, "greenMultiplier");
    PROP(2, "blueMultiplier");
    PROP(3, "alphaMultiplier");
    PROP(4, "redOffset");
    PROP(5, "greenOffset");
    PROP(6, "blueOffset");
    PROP(7, "alphaOffset");
    PROP(8, "rgb");
#undef PROP
}
