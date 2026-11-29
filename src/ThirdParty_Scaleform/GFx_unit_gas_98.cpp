// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"

struct FUN_0095B880_t
{
    void FUN_0095B880(const GASString &, GFxCharacterHandle *, GASObject *, const GASFunctionRef &);
};

// FUNCTION: 0x009CB4A0
void GASExternalInterfaceCtorFunction::AddCallback(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs >= 3)
    {
        GFxMovieRoot *root = fn.Env->GetMovieRoot();
        const GASString name = fn.Arg(0).ToString(fn.Env, -1);
        const GASFunctionRef callback = fn.Arg(2).ToFunction(fn.Env);
        GPtr<GFxCharacterHandle> handle;
        GPtr<GASObject> object;
        if (fn.Arg(1).GetType() == GASValue::CHARACTER)
        {
            GPtr<GFxASCharacter> character(fn.Arg(1).ToASCharacter(fn.Env));
            if (character)
                handle = character->GetCharacterHandle();
        }
        else
            object = fn.Arg(1).ToObject(fn.Env);
        reinterpret_cast<FUN_0095B880_t *>(root)->FUN_0095B880(name, handle, object, callback);
        fn.Result->SetBool(true);
    }
}
