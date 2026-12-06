// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxSoundObject.h"

extern const GASNameFunction g_gasSelectionFunctionTable[];

#pragma inline_depth(1)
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
// FUNCTION: 0x009BE3E0 GASSelection::DoTransferFocus
void GASSelection::DoTransferFocus(const GASFnCall &call)
{
    GFxMovieRoot *root = call.Env->GetMovieRoot();
    GFxFocusMovedType fmt = GFxFocusMovedType(int(call.Arg(1).ToNumber(call.Env)));
    root->TransferFocus(call.Arg(0).ToASCharacter(call.Env), fmt);
}

// FUNCTION: 0x009BE430
void GASSelectionProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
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

#pragma inline_depth(1)
static __forceinline GPtr<GFxASCharacter> SelectionFocus(GASEnvironment *env)
{
    return env->GetMovieRoot()->GetFocusedCharacter();
}

#pragma inline_depth()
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

#pragma inline_depth()
// FUNCTION: 0x009BE990 GASSelectionCtorFunction::CaptureFocus
void GASSelectionCtorFunction::CaptureFocus(const GASFnCall &call)
{
    call.Result->SetUndefined();

    bool grab;
    if (call.NArgs >= 1)
        grab = call.Arg(0).ToBool(call.Env);
    else
        grab = true;
    GFxMovieRoot *root = call.Env->GetMovieRoot();
    GPtr<GFxASCharacter> focused = root->GetFocusedCharacter();
    if (!focused)
    {
        root->ActivateFocusCapture();
        focused = root->GetFocusedCharacter();
    }
    if (grab)
    {
        if (focused && focused->IsFocusEnabled())
        {
            root->SetKeyboardFocusTo(focused);
        }
    }
    else
    {
        root->HideFocusRect();
    }
    if (focused)
        call.Result->SetAsCharacter(focused);
}

// FUNCTION: 0x009BEA70 GASSelectionCtorFunction::MoveFocus
void GASSelectionCtorFunction::MoveFocus(const GASFnCall &call)
{
    call.Result->SetUndefined();
    if (call.NArgs == 0)
        return;
    GFxMovieRoot *root = call.Env->GetMovieRoot();
    GPtr<GFxASCharacter> start =
        (call.NArgs >= 2) ? call.Arg(1).ToASCharacter(call.Env) : root->GetFocusedCharacter().GetPtr();
    GASString key = call.Arg(0).ToString(call.Env);
    GFxSpecialKeysState keys;
    short code;
    if (key == "up")
        code = GFxKey::Up;
    else if (key == "down")
        code = GFxKey::Down;
    else if (key == "left")
        code = GFxKey::Left;
    else if (key == "right")
        code = GFxKey::Right;
    else if (key == "tab")
        code = GFxKey::Tab;
    else if (key == "shifttab")
    {
        keys.SetShiftPressed(true);
        code = GFxKey::Tab;
    }
    else
        return;
    GFxMovieRoot::ProcessFocusKeyInfo info;
    root->InitFocusKeyInfo(&info);
    info.CurFocused = start;
    info.ManualFocus = 1;
    root->ProcessFocusKey(code, GFxEvent::KeyDown, keys, &info);
    root->FinalizeProcessFocusKey(&info);
    call.Result->SetAsCharacter(info.CurFocused);
}

// FUNCTION: 0x009BECA0 GASSelectionCtorFunction::GetMember
bool GASSelectionCtorFunction::GetMember(GASEnvironment *env, const GASString &name, GASValue *out)
{
    if (env->CheckExtensions())
    {
        GFxMovieRoot *root = env->GetMovieRoot();
        if (name == "captureFocus")
        {
            *out = GASValue(GASSelectionCtorFunction::CaptureFocus);
            return true;
        }
        else if (name == "disableFocusAutoRelease")
        {
            if (root->DisableFocusAutoRelease.IsDefined())
                out->SetBool(root->DisableFocusAutoRelease.IsTrue());
            else
                out->SetUndefined();
            return true;
        }
        else if (name == "alwaysEnableArrowKeys")
        {
            if (root->AlwaysEnableFocusArrowKeys.IsDefined())
                out->SetBool(root->AlwaysEnableFocusArrowKeys.IsTrue());
            else
                out->SetUndefined();
            return true;
        }
        else if (name == "disableFocusRolloverEvent")
        {
            if (root->DisableFocusRolloverEvent.IsDefined())
                out->SetBool(root->DisableFocusRolloverEvent.IsTrue());
            else
                out->SetUndefined();
            return true;
        }
        else if (name == "disableFocusKeys")
        {
            if (root->DisableFocusKeys.IsDefined())
                out->SetBool(root->DisableFocusKeys.IsTrue());
            else
                out->SetUndefined();
            return true;
        }
        else if (name == "modalClip")
        {
            out->SetAsCharacter(root->GetModalClip());
            return true;
        }
        else if (name == "moveFocus")
        {
            *out = GASValue(GASSelectionCtorFunction::MoveFocus);
            return true;
        }
    }
    return GASObject::GetMember(env, name, out);
}

// FUNCTION: 0x009BEE80 GASSelection::BroadcastOnSetFocus
void GASSelection::BroadcastOnSetFocus(GASEnvironment *env, GFxASCharacter *oldFocused, GFxASCharacter *newFocused)
{
    GASValue selectionValue;
    if (env->GetGC()->pGlobal->GetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_Selection), &selectionValue))
    {
        GASObjectInterface *selection = selectionValue.ToObject(env);
        if (selection)
        {
            if (newFocused)
                env->Push(GASValue(newFocused));
            else
                env->Push(GASValue::NULLTYPE);
            if (oldFocused)
                env->Push(GASValue(oldFocused));
            else
                env->Push(GASValue::NULLTYPE);
            GASAsBroadcaster::BroadcastMessage(env, selection, env->CreateConstString("onSetFocus"), 2,
                                               env->GetTopIndex());
            env->Drop(2);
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

// FUNCTION: 0x009BF190 GASPrototype<GASSelection,GASEnvironment>::GASPrototype

// FUNCTION: 0x009BF280 GASPrototype<GASSelection,GASEnvironment>::~GASPrototype
template GASPrototype<GASSelection, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BF310
GASSelectionProto::GASSelectionProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASSelection>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasSelectionFunctionTable, prototype);
}

const GASNameFunction GASSelectionCtorFunction::StaticFunctionTable[] = {
    {"getBeginIndex", &GASSelectionCtorFunction::GetBeginIndex},
    {"getCaretIndex", &GASSelectionCtorFunction::GetCaretIndex},
    {"getEndIndex", &GASSelectionCtorFunction::GetEndIndex},
    {"getFocus", &GASSelectionCtorFunction::GetFocus},
    {"setFocus", &GASSelectionCtorFunction::SetFocus},
    {"setSelection", &GASSelectionCtorFunction::SetSelection},
    {0, 0}};

const GASNameFunction g_gasSelectionFunctionTable[] = {
    {"addListener", &GASSoundProto::GetTransform},    {"broadcastMessage", &GASSoundProto::GetTransform},
    {"getBeginIndex", &GASSoundProto::GetTransform},  {"getCaretIndex", &GASSoundProto::GetTransform},
    {"getEndIndex", &GASSoundProto::GetTransform},    {"getFocus", &GASSoundProto::GetTransform},
    {"setFocus", &GASSoundProto::GetTransform},       {"setSelection", &GASSoundProto::GetTransform},
    {"removeListener", &GASSoundProto::GetTransform}, {0, 0}};

// FUNCTION: 0x009BF360
GASFunctionRef GASSelectionCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASSelectionCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASSelectionProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Selection, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Selection), GASValue(ctor));
    return ctor;
}
