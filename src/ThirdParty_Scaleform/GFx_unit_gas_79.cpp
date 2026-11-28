#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009C4250_FUN_009C4250.cpp
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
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
    GASObject(int) throw();
    int pad18[6];
    void FUN_00920440(GASEnvironment *, GASObject *);
};
struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Ptr
{
    Obj *p;
};
struct Object;
struct Data
{
    char pad[0x44];
    int unk44;
    char pad48[4];
    int unk4C, unk50;
    char pad54[0x22c];
    Object *unk280;
};
struct Env
{
    char pad[0x78];
    Data *unk78;
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
Obj *__fastcall FUN_0093ACF0(void *, void *, Object *, int *, int, int);
class GASTransformObject : public GASObject
{
  public:
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual ~GASTransformObject() throw();
    int unk30;
    int unk34;
    volatile int unk38;
    Obj *unk3C;
    Obj *unk40;
    Obj *unk44;
    void FUN_009C3870(Obj *);
    GASTransformObject(Env *, Obj *) throw();
};
// Initializes transform object references using the environment.
// FUNCTION: 0x009C4250
GASTransformObject::GASTransformObject(Env *env, Obj *obj) throw() : GASObject(0)
{

    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    (Obj *volatile &)unk3C = 0;
    (Obj *volatile &)unk40 = 0;
    (Obj *volatile &)unk44 = 0;
    FUN_009C3870(obj);
    ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(env->unk78, (Ptr *)&obj, 12);
    ((GASObjectInterface *)this);
    ((GASObject *)((char *)this + 0x10))->FUN_00920440((GASEnvironment *)&env->unk78, (GASObject *)obj);
    if (obj)
        obj->ops->release(obj, 0);
    Obj *p = ((Obj * (__thiscall *)(void *, Object *, int *, int, int)) FUN_0093ACF0)(env, env->unk78->unk280,
                                                                                      &env->unk78->unk44, 0, -1);
    if (unk3C)
        unk3C->ops->release(unk3C, 0);
    unk3C = p;
    p = ((Obj * (__thiscall *)(void *, Object *, int *, int, int)) FUN_0093ACF0)(env, env->unk78->unk280,
                                                                                 &env->unk78->unk50, 0, -1);
    if (unk40)
        unk40->ops->release(unk40, 0);
    unk40 = p;
    p = ((Obj * (__thiscall *)(void *, Object *, int *, int, int)) FUN_0093ACF0)(env, env->unk78->unk280,
                                                                                 &env->unk78->unk4C, 0, -1);
    if (unk44)
        unk44->ops->release(unk44, 0);
    unk44 = p;
}
