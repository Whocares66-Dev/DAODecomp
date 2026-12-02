// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009BE430
void GASSelectionProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x009BE450
GASSelectionCtorFunction::GASSelectionCtorFunction(GASStringContext *context)
    : GASCFunctionObject(GASSelectionProto::GlobalCtor)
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

static __forceinline bool FindFocusPath(GASEnvironment *env, const GASString &path, GASValue *presult)
{
    GASEnvironment::GetVarParams params;
    params.pVarName = &path;
    params.pResult = presult;
    params.pWithStack = 0;
    params.ppLastTarget = 0;
    params.pOwner = 0;
    params.ExcludeFlags = 0;
    return env->FindVariable(&params);
}

// FUNCTION: 0x009BE500
void GASSelectionCtorFunction::SetFocus(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 1 || !fn.Env)
        return;

    GPtr<GFxASCharacter> newFocus;
    if (fn.Arg(0).IsString())
    {
        GASValue val;
        bool found = FindFocusPath(fn.Env, fn.Arg(0).ToString(fn.Env), &val);
        if (found && val.IsCharacter())
            newFocus = val.ToASCharacter(fn.Env);
    }
    else
        newFocus = fn.Arg(0).ToASCharacter(fn.Env);
    if (newFocus)
    {
        if (newFocus->IsFocusEnabled())
        {
            fn.Env->GetMovieRoot()->SetKeyboardFocusTo(newFocus);
            fn.Result->SetBool(true);
        }
    }
    else
    {
        fn.Env->GetMovieRoot()->SetKeyboardFocusTo(NULL);
        fn.Result->SetBool(true);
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

#pragma inline_depth()

// FUNCTION: 0x009BF040
void GASSelection::QueueSetFocus(GASEnvironment *penv, GFxASCharacter *pNewFocus, GFxFocusMovedType fmt)
{
    GASValueArray params;
    if (pNewFocus)
        params.push_back(GASValue(pNewFocus));
    else
        params.push_back(GASValue(GASValue::NULLTYPE));
    params.push_back(GASValue((int)fmt));
    GFxMovieRoot::ActionEntry *pe = penv->GetMovieRoot()->InsertEmptyAction();
    pe->SetAction(penv->GetMovieRoot()->GetLevelMovie(0), DoTransferFocus, &params);
}
