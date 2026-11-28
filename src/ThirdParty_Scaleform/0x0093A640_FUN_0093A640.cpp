#include "GASEnvironment.h" // verified class header (tools/adopt.py)
struct BoolValue
{
    bool v;
    __forceinline BoolValue(bool b) : v(b)
    {
    }
};
struct GASValue
{
    unsigned char type;
    char pad1[3];
    bool b;
    void FUN_00983360();
    __forceinline void SetBool(BoolValue v)
    {
        FUN_00983360();
        b = v.v;
        type = 2;
    }
    __forceinline void SetUndefined()
    {
        FUN_00983360();
        type = 0;
    }
};
struct GASStringNode;
struct GASStringManager
{
    char pad0[0x108];
    GASStringNode *builtin;
};

struct GASString
{
    GASStringNode *node;
};
struct GASObjectData
{
    char pad0[0x294];
    unsigned char flag;
};
struct GASObject
{
    char pad0[0x20];
    GASObjectData *data;
    bool FUN_009C7860(GASEnvironment *env, const GASString &name, GASValue *val);
};
struct GASGlobalObject : GASObject
{
    bool FUN_0093A640(GASEnvironment *env, const GASString &name, GASValue *val);
};
// Returns the global object's boolean flag for its built-in string key, or
// delegates to GASObject.
// FUNCTION: 0x0093A640
bool GASGlobalObject::FUN_0093A640(GASEnvironment *env, const GASString &name, GASValue *val)
{
    if (name.node == reinterpret_cast<GASStringManager *>(env->unk78)->builtin)
    {
        unsigned char f = data->flag;
        if (f)
        {
            val->SetBool(f == 1);
            return true;
        }
        val->SetUndefined();
        return false;
    }
    return GASObject::FUN_009C7860(env, name, val);
}
