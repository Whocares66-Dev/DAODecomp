#include "GASEnvironment.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"

class RefObj
{
  public:
    void *data;
    int unk4, unk8, refs;
    void FUN_009802B0();
};
struct Node
{
    void *data;
    int unk4, unk8, refs;
};
struct Object
{
    Node *node;
    int FUN_0097FD20(int);
    Node **FUN_009806C0(Node **, int, int);
};
struct ScaleformStringRef
{
    Node *node;
    int GetLengthCached();
};
class GASValue
{
  public:
    unsigned char type;
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    double FUN_00983A20(GASEnvironment *) const;
};
class GASObject
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual bool v41(void *, unsigned *, bool);
};
class ScaleformContext
{
  public:
    GASObject *FUN_00934930(Node **, int);
};
static __forceinline void release(Node *n)
{
    if (--n->refs == 0)
        ((RefObj *)n)->FUN_009802B0();
}
// Resolves a tagged value to an object and index.
// From src/ThirdParty_Scaleform/0x00935490_FUN_00935490.cpp
// FUNCTION: 0x00935490
bool __stdcall FUN_00935490(GASEnvironment *env, GASValue *value, GASObject **out, unsigned *index)
{
    GASObject *object = (GASObject *)env->unk74;
    bool result = false;
    if (value->type == 5)
    {
        Object str;
        value->FUN_00983980((int *)&str, env, -1);
        int len = ((ScaleformStringRef *)&str)->GetLengthCached();
        for (int i = 0; i < len; ++i)
        {
            if (str.FUN_0097FD20(i) == ':')
            {
                Node *prefix;
                str.FUN_009806C0(&prefix, 0, i);
                object = ((ScaleformContext *)env)->FUN_00934930(&prefix, 0);
                if (object)
                {
                    if (i < len)
                    {
                        Node *suffix;
                        Node **s = str.FUN_009806C0(&suffix, i + 1, len + 1);
                        Node *p = *s;
                        ++p->refs;
                        release(str.node);
                        str.node = p;
                        release(suffix);
                        release(prefix);
                        break;
                    }
                    object = 0;
                }
                release(prefix);
            }
        }
        if (object)
        {
            void *name = str.node->data;
            if (object->v41(name, index, true))
                result = true;
        }
        release(str.node);
    }
    else if (value->type != 6 && (value->type == 3 || value->type == 4))
    {
        *index = (unsigned)(value->FUN_00983A20(env) - 1.0);
        result = true;
    }
    if (result && out)
        *out = object;
    return result;
}

class RefThing
{
  public:
    int *FUN_00419080();
};
class GFxMouseState
{
  public:
    int *unk0;
    RefThing *unk4;
    int *unk8;
    RefThing *unkC;
    char pad10[0x1c];
    unsigned char unk2C_0 : 1;
    unsigned char unk2C_1 : 1;
    unsigned char unk2C_rest : 6;
    void SetActiveEntity(RefThing *);
};
__forceinline void release(int *p)
{
    if (p && --*p == 0)
        GMemory::Free(p);
}
__forceinline void setflag(GFxMouseState *s, RefThing *p)
{
    s->unk2C_0 = p == 0;
}
// From src/ThirdParty_Scaleform/0x00952150_GFxMouseState_SetActiveEntity.cpp
// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(RefThing *entity)
{
    if (unk0)
        ++*unk0;
    release(unk8);
    RefThing *target = entity;
    unk8 = (int *volatile &)unk0;
    target = (RefThing *volatile &)entity;
    _ReadWriteBarrier();
    unkC = unk4;
    _ReadWriteBarrier();
    unk2C_1 = unk2C_0;
    unk4 = target;
    if (target)
    {
        int *p = target->FUN_00419080();
        release(unk0);
        unk0 = p;
    }
    else
    {
        release(unk0);
        unk0 = 0;
    }
    setflag(this, target);
}
