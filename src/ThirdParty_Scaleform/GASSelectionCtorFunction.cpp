// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009BE3E0 GASSelection::DoTransferFocus
void GASSelection::DoTransferFocus(const GASFnCall &fn)
{
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    GFxFocusMovedType fmt = GFxFocusMovedType(int(fn.Arg(1).ToNumber(fn.Env)));
    proot->TransferFocus(fn.Arg(0).ToASCharacter(fn.Env), fmt);
}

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

// GASEnvironment::FindVariable(path, presult) as the GFx headers inline it: a GetVarParams on the stack.
static __forceinline bool FindPathVariable(GASEnvironment *penv, const GASString &path, GASValue *presult)
{
    GASEnvironment::GetVarParams params;
    params.pVarName = &path;
    params.pResult = presult;
    params.pWithStack = 0;
    params.ppLastTarget = 0;
    params.pOwner = 0;
    params.ExcludeFlags = 0;
    return penv->FindVariable(&params, false, 0);
}

// FUNCTION: 0x009BE500 GASSelectionCtorFunction::SetFocus
void GASSelectionCtorFunction::SetFocus(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 1 || !fn.Env)
        return;

    GPtr<GFxASCharacter> newFocus;
    if (fn.Arg(0).IsString())
    {
        GASValue val;
        bool retVal = FindPathVariable(fn.Env, fn.Arg(0).ToString(fn.Env), &val);
        if (retVal && val.IsCharacter())
        {
            newFocus = val.ToASCharacter(fn.Env);
        }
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

// FUNCTION: 0x009BE990 GASSelectionCtorFunction::CaptureFocus
void GASSelectionCtorFunction::CaptureFocus(const GASFnCall &fn)
{
    fn.Result->SetUndefined();

    bool capture;
    if (fn.NArgs >= 1)
        capture = fn.Arg(0).ToBool(fn.Env);
    else
        capture = true;
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    GPtr<GFxASCharacter> focusedChar = proot->GetFocusedCharacter();
    if (!focusedChar)
    {
        proot->ActivateFocusCapture();
        focusedChar = proot->GetFocusedCharacter();
    }
    if (capture)
    {
        if (focusedChar && focusedChar->IsFocusEnabled())
        {
            proot->SetKeyboardFocusTo(focusedChar);
        }
    }
    else
    {
        proot->HideFocusRect();
    }
    if (focusedChar)
        fn.Result->SetAsCharacter(focusedChar);
}

// FUNCTION: 0x009BEA70 GASSelectionCtorFunction::MoveFocus
void GASSelectionCtorFunction::MoveFocus(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs == 0)
        return;
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    GPtr<GFxASCharacter> startChar =
        (fn.NArgs >= 2) ? fn.Arg(1).ToASCharacter(fn.Env) : proot->GetFocusedCharacter().GetPtr();
    GASString keyName = fn.Arg(0).ToString(fn.Env);
    GFxSpecialKeysState specialKeys;
    short keycode;
    if (keyName == "up")
        keycode = GFxKey::Up;
    else if (keyName == "down")
        keycode = GFxKey::Down;
    else if (keyName == "left")
        keycode = GFxKey::Left;
    else if (keyName == "right")
        keycode = GFxKey::Right;
    else if (keyName == "tab")
        keycode = GFxKey::Tab;
    else if (keyName == "shifttab")
    {
        specialKeys.SetShiftPressed(true);
        keycode = GFxKey::Tab;
    }
    else
        return;
    GFxMovieRoot::ProcessFocusKeyInfo focusInfo;
    proot->FUN_00952810(&focusInfo);
    focusInfo.CurFocused = startChar;
    focusInfo.unk1A = 1;
    proot->ProcessFocusKey(keycode, GFxEvent::KeyDown, specialKeys, &focusInfo);
    proot->FinalizeProcessFocusKey(&focusInfo);
    fn.Result->SetAsCharacter(focusInfo.CurFocused);
}

// FUNCTION: 0x009BECA0 GASSelectionCtorFunction::GetMember
bool GASSelectionCtorFunction::GetMember(GASEnvironment *penv, const GASString &name, GASValue *pval)
{
    if (penv->CheckExtensions())
    {
        GFxMovieRoot *proot = penv->GetMovieRoot();
        if (name == "captureFocus")
        {
            *pval = GASValue(GASSelectionCtorFunction::CaptureFocus);
            return true;
        }
        else if (name == "disableFocusAutoRelease")
        {
            if (proot->DisableFocusAutoRelease.IsDefined())
                pval->SetBool(proot->DisableFocusAutoRelease.IsTrue());
            else
                pval->SetUndefined();
            return true;
        }
        else if (name == "alwaysEnableArrowKeys")
        {
            if (proot->AlwaysEnableFocusArrowKeys.IsDefined())
                pval->SetBool(proot->AlwaysEnableFocusArrowKeys.IsTrue());
            else
                pval->SetUndefined();
            return true;
        }
        else if (name == "disableFocusRolloverEvent")
        {
            if (proot->DisableFocusRolloverEvent.IsDefined())
                pval->SetBool(proot->DisableFocusRolloverEvent.IsTrue());
            else
                pval->SetUndefined();
            return true;
        }
        else if (name == "disableFocusKeys")
        {
            if (proot->DisableFocusKeys.IsDefined())
                pval->SetBool(proot->DisableFocusKeys.IsTrue());
            else
                pval->SetUndefined();
            return true;
        }
        else if (name == "modalClip")
        {
            pval->SetAsCharacter(proot->GetModalClip());
            return true;
        }
        else if (name == "moveFocus")
        {
            *pval = GASValue(GASSelectionCtorFunction::MoveFocus);
            return true;
        }
    }
    return GASObject::GetMember(penv, name, pval);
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

// FUNCTION: 0x009BEE80 GASSelection::BroadcastOnSetFocus
void GASSelection::BroadcastOnSetFocus(GASEnvironment *penv, GFxASCharacter *pOldFocus, GFxASCharacter *pNewFocus)
{
    GASValue selectionCtorVal;
    if (penv->GetGC()->pGlobal->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_Selection), &selectionCtorVal))
    {
        GASObjectInterface *pselectionObj = selectionCtorVal.ToObject(penv);
        if (pselectionObj)
        {
            if (pNewFocus)
                penv->Push(GASValue(pNewFocus));
            else
                penv->Push(GASValue::NULLTYPE);
            if (pOldFocus)
                penv->Push(GASValue(pOldFocus));
            else
                penv->Push(GASValue::NULLTYPE);
            GASAsBroadcaster::BroadcastMessage(penv, pselectionObj, penv->CreateConstString("onSetFocus"), 2,
                                               penv->GetTopIndex());
            penv->Drop(2);
        }
    }
}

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
