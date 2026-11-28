#include "GASFnCall.h"        // verified class header (tools/adopt.py)
#include "GASGlobalContext.h" // verified class header (tools/adopt.py)
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State
struct GASObject;
struct GASEnvironment;
struct GASArrayObject;
struct GASString
{
    void *node;
};

struct Dispatch
{
    void *retain;
    void(__fastcall *release)(GASArrayObject *, int);
};
struct GASArrayObject
{
    int unk0, unk4;
    Dispatch *unk8;
    void FUN_009B6E70(GASEnvironment *, struct GASValue *);
};
struct ArrayValue : GASValue
{
    int extra;
    GASValue *FUN_00982B90(GASArrayObject *);
    void FUN_00983360();
    void FUN_00984200(GASArrayObject *);
};
struct ArrayCall : GASFnCall
{
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
    GASValue *FUN_00983430(unsigned);
};

GASArrayObject *__fastcall FUN_0093ACF0(GASEnvironment *, void *, GASObject *, const GASString &, int, int);

__forceinline GASObject *GetConstructor(GASEnvironment *env)
{
    return reinterpret_cast<GASObject *>(reinterpret_cast<GASGlobalContext *>(env->unk78)->o290);
}
__forceinline GASArrayObject *MakeArray(GASEnvironment *e, const GASString &name)
{
    GASObject *constructor = GetConstructor(e);
    return FUN_0093ACF0(e, constructor, constructor, name, 0, -1);
}
class GASArrayProto
{
  public:
    static void concat(GASFnCall *);
};

// FUNCTION: 0x009B6FD0
void GASArrayProto::concat(GASFnCall *fn)
{
    if (!static_cast<ArrayCall *>(fn)->FUN_00982E20(7))
    {
        static_cast<ArrayCall *>(fn)->FUN_00982E40("Array", 0, 0);
        return;
    }

    GASArrayObject *array = fn->unk08 ? (GASArrayObject *)((char *)fn->unk08 - 0x10) : 0;
    GASGlobalContext *c = reinterpret_cast<GASGlobalContext *>(reinterpret_cast<GASEnvironment *>(fn->unk18)->unk78);
    GASArrayObject *result = MakeArray(reinterpret_cast<GASEnvironment *>(fn->unk18),
                                       *reinterpret_cast<GASString *>(reinterpret_cast<char *>(c) + 0x18));
    if (result)
    {
        int valueStorage[4];
        ArrayValue &value = *reinterpret_cast<ArrayValue *>(valueStorage);
        value.FUN_00982B90(array);
        result->FUN_009B6E70(reinterpret_cast<GASEnvironment *>(fn->unk18), &value);
        if (value.type >= 5)
            value.FUN_00983360();
        for (int i = 0; i < fn->unk1C; ++i)
            result->FUN_009B6E70(reinterpret_cast<GASEnvironment *>(fn->unk18),
                                 static_cast<ArrayCall *>(fn)->FUN_00983430(i));
    }
    reinterpret_cast<ArrayValue *>(fn->unk04)->FUN_00984200(result);
    if (result)
        result->unk8->release(result, 0);
}
