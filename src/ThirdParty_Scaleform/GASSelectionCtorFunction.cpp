// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxSprite.h"

void FUN_009BE430(const GASFnCall &fn);

// FUNCTION: 0x009BE450
GASSelectionCtorFunction::GASSelectionCtorFunction(GASStringContext *context) : GASCFunctionObject(FUN_009BE430)
{
    GASStringContext *__restrict saved = context;
    GASObjectInterface *__restrict object = this;
    GASAsBroadcaster::Initialize(context, object);
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

#pragma inline_depth(1)
static __forceinline GPtr<GFxASCharacter> SelectionFocus(GASEnvironment *env)
{
    return env->GetMovieRoot()->GetFocusedCharacter();
}

// FUNCTION: 0x009BE680
void GASSelectionCtorFunction::GetFocus(const GASFnCall &fn)
{
    fn.Result->SetNull();
    if (fn.Env)
    {
        GPtr<GFxASCharacter> focused = SelectionFocus(fn.Env);
        if (focused)
            fn.Result->SetString(focused->GetCharacterHandle()->GetNamePath());
    }
}

// FUNCTION: 0x009BE6F0
void GASSelectionCtorFunction::GetCaretIndex(const GASFnCall &fn)
{
    fn.Result->SetNumber(-1);
    if (fn.Env)
    {
        GPtr<GFxASCharacter> focused = SelectionFocus(fn.Env);
        if (focused && focused->GetObjectType() == GASObjectInterface::Object_TextField)
            fn.Result->SetNumber(static_cast<GFxEditTextCharacter *>(focused.GetPtr())->GetCaretIndex());
    }
}

// FUNCTION: 0x009BE790
void GASSelectionCtorFunction::SetSelection(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.Env)
    {
        GPtr<GFxASCharacter> focused = SelectionFocus(fn.Env);
        if (focused && focused->GetObjectType() == GASObjectInterface::Object_TextField)
        {
            GFxEditTextCharacter *text = static_cast<GFxEditTextCharacter *>(focused.GetPtr());
            text->SetSelection((SPInt)fn.Arg(0).ToNumber(fn.Env), (SPInt)fn.Arg(1).ToNumber(fn.Env));
        }
    }
}

// FUNCTION: 0x009BE830
void GASSelectionCtorFunction::GetBeginIndex(const GASFnCall &fn)
{
    fn.Result->SetNumber(-1);
    if (fn.Env)
    {
        GPtr<GFxASCharacter> focused = SelectionFocus(fn.Env);
        if (focused && focused->GetObjectType() == GASObjectInterface::Object_TextField)
            fn.Result->SetNumber(static_cast<GFxEditTextCharacter *>(focused.GetPtr())->GetBeginIndex());
    }
}

// FUNCTION: 0x009BE8E0
void GASSelectionCtorFunction::GetEndIndex(const GASFnCall &fn)
{
    fn.Result->SetNumber(-1);
    if (fn.Env)
    {
        GPtr<GFxASCharacter> focused = SelectionFocus(fn.Env);
        if (focused && focused->GetObjectType() == GASObjectInterface::Object_TextField)
            fn.Result->SetNumber(static_cast<GFxEditTextCharacter *>(focused.GetPtr())->GetEndIndex());
    }
}

// FUNCTION: 0x009BE260
bool GASSelectionCtorFunction::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                         const GASPropFlags &flags)
{
    if (penv->CheckExtensions())
    {
        GFxMovieRoot *proot = penv->GetMovieRoot();
        if (name == "disableFocusAutoRelease")
        {
            proot->DisableFocusAutoRelease = val.ToBool(penv);
            return true;
        }
        else if (name == "alwaysEnableArrowKeys")
        {
            proot->AlwaysEnableFocusArrowKeys = val.ToBool(penv);
            return true;
        }
        else if (name == "disableFocusRolloverEvent")
        {
            proot->DisableFocusRolloverEvent = val.ToBool(penv);
            return true;
        }
        else if (name == "disableFocusKeys")
        {
            proot->DisableFocusKeys = val.ToBool(penv);
            return true;
        }
        else if (name == "modalClip")
        {
            GFxASCharacter *pch = val.ToASCharacter(penv);
            if (pch && pch->GetObjectType() == Object_Sprite)
                proot->SetModalClip(static_cast<GFxSprite *>(pch));
            else
                proot->SetModalClip(NULL);
            return true;
        }
    }
    return GASObject::SetMember(penv, name, val, flags);
}
