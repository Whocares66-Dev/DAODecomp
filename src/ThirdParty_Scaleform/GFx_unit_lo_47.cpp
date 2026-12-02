// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// Registers or removes a class by name after validating its arguments.
// From src/ThirdParty_Scaleform/0x0099B460_FUN_0099B460.cpp
// FUNCTION: 0x0099B460
void GASObjectCtorFunction::RegisterClass(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 2)
    {
        fn.Env->LogScriptError("Error: Too few parameters for Object.registerClass (%d)", fn.NArgs);
        return;
    }
    GASGlobalContext *context = fn.Env->GetGC();
    GASString name = fn.Arg(0).ToString(fn.Env);
    if (fn.Arg(1).IsFunction())
    {
        GASFunctionRef constructor = fn.Arg(1).ToFunction(fn.Env);
        bool registered = context->RegisterClass(fn.Env->GetSC(), name, constructor);
        fn.Result->SetBool(registered);
    }
    else if (fn.Arg(1).GetType() == GASValue::NULLTYPE)
    {
        bool unregistered = context->UnregisterClass(fn.Env->GetSC(), name);
        fn.Result->SetBool(unregistered);
    }
    else
    {
        GASString second = fn.Arg(1).ToString(fn.Env);
        fn.Env->LogScriptError("Error: Second parameter of Object.registerClass(%s, %s) "
                               "should be function or null\n",
                               name.ToCStr(), second.ToCStr());
    }
}

struct Ref
{
    int pad[4];
    unsigned hash;
};
struct Obj
{
    int next;
    Ref *ref;
    int payload[4];
    Obj(const Obj &);
};
struct ScaleformThing
{
    void Destroy();
};
struct Table
{
    int count;
    unsigned mask;
    Obj entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099BB80(Ref **key);
};
