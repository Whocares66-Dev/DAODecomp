// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"
#include "gfx/GFxSprite.h"
#include "GFxUserEventHandler.h"
#include "gfx/GFxSoundObject.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxPoint.h"

template <> inline __declspec(noinline) Double TwipsToPixels<Double>(Double x)
{
    return Double((x) / Double(20.));
}

template <> inline GWeakPtr<GRefCountBaseImpl>::operator GPtr<GRefCountBaseImpl>()
{
    CheckProxy();
    return GPtr<GRefCountBaseImpl>(pObject);
}

template <> inline __declspec(noinline) void GASEnvironment::Push<Double>(const Double &val)
{
    Stack.Push(val);
}

template <> inline __declspec(noinline) void GASEnvironment::Push<int>(const int &val)
{
    Stack.Push(val);
}

template <> inline __declspec(noinline) void GASEnvironment::Push<GASValue::type>(const GASValue::type &val)
{
    Stack.Push(val);
}

template <> inline __declspec(noinline) void GASEnvironment::Push<GASString>(const GASString &val)
{
    Stack.Push(val);
}

extern const GASNameFunction g_gasMouseFunctionTable[];

// The linker folded this with the identical GASSelectionProto::GlobalCtor (0x009BE430); the exe keeps one copy.
void GASMouseProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x00920130 TwipsToPixels<double>

// The exe calls the twips conversion of a Double out of line (x * 20.0).
// FUNCTION: 0x00920140
template <> inline __declspec(noinline) Double PixelsToTwips<Double>(Double x)
{
    return Double((x)*Double(20.));
}

// FUNCTION: 0x0092B7C0 GFxMouseState::GetTopmostEntity

inline __declspec(noinline) GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

// FUNCTION: 0x00936D30 std::garray_base<GWeakPtr<GRefCountBaseImpl> >::remove

// FUNCTION: 0x0096EF90
void GFx_GenerateMouseEvents(UInt mouseIndexArg, GFxMouseState *msArg)
{
    GPtr<GFxASCharacter> activeEntityVar = msArg->GetActiveEntity();
    GPtr<GFxASCharacter> topmostEntityVar = msArg->GetTopmostEntity();

    if (msArg->PrevButtonsState & 1)
    {
        if (!msArg->MouseInsideEntityLast)
        {
            if (topmostEntityVar == activeEntityVar)
            {
                if (activeEntityVar)
                {
                    activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                              (UInt8)mouseIndexArg,
                                                              activeEntityVar->IncrementRollOverCnt()));
                }
                msArg->MouseInsideEntityLast = true;
            }
        }
        else if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = false;
        }

        if ((!activeEntityVar || activeEntityVar->GetTrackAsMenu()) && topmostEntityVar &&
            topmostEntityVar != activeEntityVar && topmostEntityVar->GetTrackAsMenu())
        {
            activeEntityVar = topmostEntityVar;
            activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                      (UInt8)mouseIndexArg, activeEntityVar->IncrementRollOverCnt()));
            msArg->MouseInsideEntityLast = true;
        }

        if (!(msArg->CurButtonsState & 1) && activeEntityVar)
        {
            if (msArg->MouseInsideEntityLast)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Release, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            else
            {
                if (!activeEntityVar->GetTrackAsMenu())
                {
                    activeEntityVar->OnButtonEvent(
                        GFxEventId(GFxEventId::Event_ReleaseOutside, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
                }
                activeEntityVar = NULL;
            }
        }
    }

    if (!(msArg->PrevButtonsState & 1))
    {
        if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            activeEntityVar = topmostEntityVar;
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOver, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->IncrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = true;
        }

        if (msArg->CurButtonsState & 1)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Press, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            msArg->MouseInsideEntityLast = true;
        }
    }

    msArg->ActiveEntity = activeEntityVar.GetPtr();
}

// FUNCTION: 0x009BF4E0 GFxASMouseListener::`scalar deleting destructor'

// Sends the cursor shape for one mouse to the movie's user event handler.
// FUNCTION: 0x009BF500
void GASMouseCtorFunction::GetButtonsState(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    UInt mouseIndex = 0;
    if (fn.NArgs > 0)
        mouseIndex = (UInt)fn.Arg(0).ToNumber(fn.Env);
    if (mouseIndex < proot->GetMouseCursorCount())
    {
        const GFxMouseState *pms = proot->GetMouseState(mouseIndex);
        fn.Result->SetNumber((GASNumber)pms->GetButtonsState());
    }
}

// FUNCTION: 0x009BF5C0
void GASMouseCtorFunction::Show(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *root = fn.Env->GetMovieRoot();
    if (root->pUserEventHandler)
    {
        UInt mouseIndex = 0;
        if (fn.NArgs >= 1)
            mouseIndex = fn.Arg(0).ToUInt32(fn.Env);
        GFxMouseCursorEvent event;
        event.MouseIndex = mouseIndex;
        event.Type = GFxEvent::DoShowMouse;
        event.CursorShape = GFxMouseCursorEvent::ARROW;
        root->pUserEventHandler->HandleEvent(root, event);
    }
    else
    {
        fn.Env->LogScriptWarning("Warning: no user event handler interface is "
                                 "installed; Mouse.show failed.\n");
    }
}

// FUNCTION: 0x009BF650
void GASMouseCtorFunction::Hide(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *root = fn.Env->GetMovieRoot();
    if (root->pUserEventHandler)
    {
        UInt mouseIndex = 0;
        if (fn.NArgs >= 1)
            mouseIndex = fn.Arg(0).ToUInt32(fn.Env);
        GFxMouseCursorEvent event;
        event.MouseIndex = mouseIndex;
        event.Type = GFxEvent::DoHideMouse;
        event.CursorShape = GFxMouseCursorEvent::ARROW;
        root->pUserEventHandler->HandleEvent(root, event);
    }
    else
    {
        fn.Env->LogScriptWarning("Warning: no user event handler interface is "
                                 "installed; Mouse.hide failed.\n");
    }
}

// FUNCTION: 0x009BF6E0
bool GASMouseCtorFunction::SetCursorType(GFxMovieRoot *proot, UInt mouseIndex, UInt cursorType)
{
    if (proot->pUserEventHandler)
    {
        proot->pUserEventHandler->HandleEvent(
            proot, GFxMouseCursorEvent(GFxMouseCursorEvent::CursorShapeType(cursorType), mouseIndex));
        return true;
    }
    return false;
}

// FUNCTION: 0x009BF730 GASMouseCtorFunction::SetCursorType
void GASMouseCtorFunction::SetCursorType(const GASFnCall &call)
{
    call.Result->SetUndefined();
    GFxMovieRoot *root = call.Env->GetMovieRoot();
    unsigned cursorType = 0;
    if (call.NArgs > 0)
        cursorType = static_cast<unsigned>(call.Arg(0).ToNumber(call.Env));
    unsigned mouse = 0;
    if (call.NArgs >= 2)
        mouse = static_cast<unsigned>(call.Arg(1).ToNumber(call.Env));
    if (!SetCursorType(root, mouse, cursorType))
        call.Env->LogScriptWarning("Warning: no user event handler interface is "
                                   "installed; Mouse.setCursorType failed.\n");
}

// Mouse.getTopMostEntity([testAll [, mouseIndex]]) or ([mouseIndex]) or (x, y
// [, testAll]).
// FUNCTION: 0x009BF800
void GASMouseCtorFunction::GetTopMostEntity(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    UInt mouseIndex = 0;
    bool testAll = true;
    bool useMouse = true;
    if (fn.NArgs >= 1)
    {
        if (fn.Arg(0).GetType() == GASValue::BOOLEAN)
        {
            testAll = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                mouseIndex = (UInt)fn.Arg(1).ToNumber(fn.Env);
        }
        else if (fn.NArgs == 1)
        {
            mouseIndex = (UInt)fn.Arg(0).ToNumber(fn.Env);
        }
        else if (fn.NArgs >= 2)
        {
            if (fn.NArgs >= 3)
                testAll = fn.Arg(2).ToBool(fn.Env);
            useMouse = false;
        }
    }
    GPointF mousePos;
    if (useMouse)
    {
        if (mouseIndex >= proot->GetMouseCursorCount())
            return;
        const GFxMouseState *pms = proot->GetMouseState(mouseIndex);
        mousePos = pms->GetLastPosition();
    }
    else
    {
        Float x = (Float)PixelsToTwips(fn.Arg(0).ToNumber(fn.Env));
        Float y = (Float)PixelsToTwips(fn.Arg(1).ToNumber(fn.Env));
        GFxSprite *pmainMovie = proot->pLevel0Movie;
        if (!pmainMovie)
            return;
        GRenderer::Matrix m = pmainMovie->GetWorldMatrix();
        m.Transform(&mousePos, GPointF(x, y));
    }
    GFxASCharacter *ptopCh = proot->GetTopMostEntity(mousePos, testAll);
    if (ptopCh)
        fn.Result->SetAsCharacter(ptopCh);
}

// FUNCTION: 0x009BFA00 GASMouseCtorFunction::GetPosition
void GASMouseCtorFunction::GetPosition(const GASFnCall &call)
{
    call.Result->SetUndefined();
    GFxMovieRoot *root = call.Env->GetMovieRoot();
    UInt mouse = 0;
    if (call.NArgs > 0)
        mouse = (UInt)call.Arg(0).ToNumber(call.Env);
    if (mouse < root->GetMouseCursorCount())
    {
        const GFxMouseState *state = root->GetMouseState(mouse);
        GPointF position = state->GetLastPosition();
        GPtr<GASPointObject> pointObject = *new GASPointObject(call.Env);
        GASPoint point(TwipsToPixels(floor(position.x + 0.5)), TwipsToPixels(floor(position.y + 0.5)));
        pointObject->SetProperties(call.Env, point);
        call.Result->SetAsObject(pointObject.GetPtr());
    }
}

// FUNCTION: 0x009BFB40
bool GASMouseCtorFunction::GetMember(GASEnvironment *penv, const GASString &name, GASValue *pval)
{
    if (penv->CheckExtensions())
    {
        if (name == penv->GetBuiltin(GASBuiltin_setCursorType))
        {
            pval->SetAsFunction(SetCursorTypeFunc);
            return true;
        }
        else if (name == penv->GetBuiltin(GASBuiltin_LEFT))
        {
            pval->SetNumber(Mouse_LEFT);
        }
        else if (name == penv->GetBuiltin(GASBuiltin_RIGHT))
        {
            pval->SetNumber(Mouse_RIGHT);
        }
        else if (name == penv->GetBuiltin(GASBuiltin_MIDDLE))
        {
            pval->SetNumber(Mouse_MIDDLE);
        }
        else if (name == penv->GetBuiltin(GASBuiltin_ARROW))
        {
            pval->SetNumber(GFxMouseCursorEvent::ARROW);
        }
        else if (name == penv->GetBuiltin(GASBuiltin_HAND))
        {
            pval->SetNumber(GFxMouseCursorEvent::HAND);
        }
        else if (name == penv->GetBuiltin(GASBuiltin_IBEAM))
        {
            pval->SetNumber(GFxMouseCursorEvent::IBEAM);
        }
        else if (name == "getTopMostEntity")
        {
            *pval = GASValue(GetTopMostEntity);
            return true;
        }
        else if (name == "getPosition")
        {
            *pval = GASValue(GetPosition);
            return true;
        }
        else if (name == "getButtonsState")
        {
            *pval = GASValue(GetButtonsState);
            return true;
        }
    }
    return GASObject::GetMember(penv, name, pval);
}

// FUNCTION: 0x009BFD20
bool GASMouseCtorFunction::HasOverriddenSetCursorType() const
{
    return SetCursorTypeFunc != GASValue(SetCursorType).ToFunction(0);
}

// FUNCTION: 0x009BFD70
bool GASMouseCtorFunction::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                     const GASPropFlags &flags)
{
    if (name == penv->GetBuiltin(GASBuiltin_setCursorType) && penv->CheckExtensions())
    {
        SetCursorTypeFunc = val.ToFunction(penv);
        penv->GetMovieRoot()->MouseCursorTypeOverridden = HasOverriddenSetCursorType();
    }
    return GASObject::SetMember(penv, name, val, flags);
}

// FUNCTION: 0x009BFDF0
void GASMouseCtorFunction::CleanupListeners()
{
    for (int i = (int)ListenerWeakRefs.size() - 1; i >= 0; --i)
    {
        if (ListenerWeakRefs[i] == static_cast<GRefCountBaseImpl *>(0))
        {
            Listeners.remove(i);
            ListenerWeakRefs.remove(i);
        }
    }
}

// FUNCTION: 0x009BFF20
void GASMouseCtorFunction::AddListener(const GASFnCall &fn)
{
    if (fn.NArgs < 1)
    {
        fn.Env->LogScriptError("Error: Mouse.addListener needs one argument (the listener object)\n");
        return;
    }

    GASObject *object = fn.Arg(0).IsObject() ? fn.Arg(0).ToObject(fn.Env) : 0;
    GFxASCharacter *character = fn.Arg(0).ToASCharacter(fn.Env);
    GASObjectInterface *listener;
    GRefCountBaseImpl *owner;
    if (object)
    {
        listener = object;
        owner = object;
    }
    else
    {
        listener = character;
        owner = character;
    }
    if (!listener)
    {
        fn.Env->LogScriptError("Error: Mouse.addListener passed a NULL object; ignored\n");
        return;
    }

    GASMouseCtorFunction *mouse = static_cast<GASMouseCtorFunction *>(fn.ThisPtr);
    mouse->CleanupListeners();
    for (UPInt i = 0; i < mouse->Listeners.size(); ++i)
    {
        if (mouse->Listeners[i] == listener)
            return;
    }
    mouse->Listeners.push_back(listener);
    mouse->ListenerWeakRefs.push_back(GWeakPtr<GRefCountBaseImpl>(owner));
}

// FUNCTION: 0x009C0060
void GASMouseCtorFunction::RemoveListener(const GASFnCall &fn)
{
    if (fn.NArgs < 1)
    {
        fn.Env->LogScriptError("Error: Mouse.removeListener needs one Argument "
                               "(the listener object)\n");
        return;
    }

    GASObject *listenerObj = fn.Arg(0).IsObject() ? fn.Arg(0).ToObject(fn.Env) : 0;
    GFxASCharacter *listenerChar = fn.Arg(0).ToASCharacter(fn.Env);
    GASObjectInterface *plistener;
    if (listenerObj)
        plistener = listenerObj;
    else
        plistener = listenerChar;

    if (plistener == NULL)
    {
        fn.Env->LogScriptError("Error: Mouse.removeListener passed a NULL object; ignored\n");
        return;
    }

    GASMouseCtorFunction *mo = static_cast<GASMouseCtorFunction *>(fn.ThisPtr);
    mo->CleanupListeners();

    for (int i = (int)mo->Listeners.size() - 1; i >= 0; --i)
    {
        if (mo->Listeners[i] == plistener)
        {
            mo->Listeners.remove(i);
            mo->ListenerWeakRefs.remove(i);
        }
    }
}

// FUNCTION: 0x009C0160 GASMouseCtorFunction::GASMouseCtorFunction
GASMouseCtorFunction::GASMouseCtorFunction(GASStringContext *sc, GFxMovieRoot *root)
    : GASCFunctionObject(GASMouseProto::GlobalCtor), SetCursorTypeFunc(0)
{
    root->pASMouseListener = this;
    for (unsigned n = 0; StaticFunctionTable[n].Name; ++n)
    {
        SetConstMemberRaw(sc, StaticFunctionTable[n].Name, GASValue(StaticFunctionTable[n].Function),
                          GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum |
                              GASPropFlags::PropFlag_ReadOnly);
    }
    SetCursorTypeFunc = GASValue(&GASMouseCtorFunction::SetCursorType).ToFunction(0);
}

// FUNCTION: 0x009C0290 GASMouseCtorFunction::IsEmpty

// FUNCTION: 0x009C02A0 GASMouseCtorFunction::~GASMouseCtorFunction

// Dispatches mouse listener callbacks (onMouseMove, onMouseDown, onMouseUp,
// onMouseWheel).
// FUNCTION: 0x009C0300
void GASMouseCtorFunction::NotifyListeners(GASEnvironment *penv, UInt mouseIndex, GASBuiltinType eventName,
                                           const GASString *ptargetName, UInt button, int delta) const
{
    if (Listeners.size() > 0)
    {
        GTL::garray<GWeakPtr<GRefCountBaseImpl> > listenerWeakRefs = ListenerWeakRefs;
        GTL::garray<GASObjectInterface *> listeners = Listeners;

        UPInt i;
        UPInt n = listeners.size();
        for (i = 0; i < n; i++)
        {
            GPtr<GRefCountBaseImpl> listenerRef = listenerWeakRefs[i];
            if (listenerRef)
            {
                GASValue method;
                GASObjectInterface *listener = listeners[i];
                GASEnvironment *penvtemp = penv;
                if (listener->IsASCharacter())
                    penvtemp = listener->ToASCharacter()->GetASEnvironment();

                GASStringContext *psc = penvtemp->GetSC();
                if (listener->GetMemberRaw(psc, psc->GetBuiltin(eventName), &method))
                {
                    bool noExt = !penv->CheckExtensions();
                    if (penv->CheckExtensions() && button > 0 &&
                        (eventName == GASBuiltin_onMouseDown || eventName == GASBuiltin_onMouseUp))
                    {
                        GASFunctionRef func = method.ToFunction(penv);
                        if (!func.IsNull())
                        {
                            if (func->GetNumArgs() <= 0)
                            {
                                if (button > 1)
                                    continue;
                                noExt = true;
                            }
                        }
                        else
                            continue;
                    }

                    int nargs = 0;
                    if (penv->CheckExtensions() && !noExt)
                    {
                        const GFxMouseState *pms = penv->GetMovieRoot()->GetMouseState(mouseIndex);
                        GPointF pt = pms->GetLastPosition();
                        penvtemp->Push(TwipsToPixels(floor(pt.y + 0.5)));
                        penvtemp->Push(TwipsToPixels(floor(pt.x + 0.5)));
                        penvtemp->Push((int)mouseIndex);
                        nargs = 3;
                    }
                    if (eventName != GASBuiltin_onMouseMove)
                    {
                        if (ptargetName && (eventName == GASBuiltin_onMouseWheel || !noExt))
                        {
                            penvtemp->Push(*ptargetName);
                            nargs++;
                        }
                        else if (nargs > 0)
                        {
                            penvtemp->Push(GASValue::NULLTYPE);
                            nargs++;
                        }
                    }
                    switch (eventName)
                    {
                    case GASBuiltin_onMouseWheel:
                        penvtemp->Push(delta);
                        nargs++;
                        break;
                    case GASBuiltin_onMouseDown:
                    case GASBuiltin_onMouseUp:
                        if (button != 0 && !noExt)
                        {
                            penvtemp->Push((GASNumber)button);
                            nargs++;
                        }
                        else if (nargs > 0)
                        {
                            penvtemp->Push(GASValue::NULLTYPE);
                            nargs++;
                        }
                        break;
                    default:
                        break;
                    }
                    GAS_Invoke(method, NULL, listener, penvtemp, nargs, penvtemp->GetTopIndex(), NULL);
                    if (nargs > 0)
                        penvtemp->Drop(nargs);
                }
            }
        }
    }
}

// FUNCTION: 0x009C06A0 GASMouseCtorFunction::OnMouseMove
void GASMouseCtorFunction::OnMouseMove(GASEnvironment *env, UInt mouse) const
{
    NotifyListeners(env, mouse, GASBuiltin_onMouseMove);
}

// FUNCTION: 0x009C06C0
void GASMouseCtorFunction::OnMouseDown(GASEnvironment *penv, UInt mouseIndex, UInt button,
                                       GFxASCharacter *ptarget) const
{
    if (ptarget)
    {
        GASString stringVal = ptarget->GetCharacterHandle()->GetNamePath();
        NotifyListeners(penv, mouseIndex, GASBuiltin_onMouseDown, &stringVal, button);
    }
    else
        NotifyListeners(penv, mouseIndex, GASBuiltin_onMouseDown, NULL, button);
}

// FUNCTION: 0x009C0730 GASMouseCtorFunction::OnMouseUp
void GASMouseCtorFunction::OnMouseUp(GASEnvironment *env, UInt mouse, UInt button, GFxASCharacter *target) const
{
    if (target)
    {
        GASString path = target->GetCharacterHandle()->GetNamePath();
        NotifyListeners(env, mouse, GASBuiltin_onMouseUp, &path, button);
    }
    else
        NotifyListeners(env, mouse, GASBuiltin_onMouseUp, NULL, button);
}

// FUNCTION: 0x009C07A0 GASMouseCtorFunction::OnMouseWheel
void GASMouseCtorFunction::OnMouseWheel(GASEnvironment *env, UInt mouse, int sdelta, GFxASCharacter *target) const
{
    if (target)
    {
        GASString path = target->GetCharacterHandle()->GetNamePath();
        NotifyListeners(env, mouse, GASBuiltin_onMouseWheel, &path, 0, sdelta);
    }
    else
        NotifyListeners(env, mouse, GASBuiltin_onMouseWheel, 0, 0, sdelta);
}

const GASNameFunction GASMouseCtorFunction::StaticFunctionTable[] = {
    {"addListener", &GASMouseCtorFunction::AddListener},
    {"removeListener", &GASMouseCtorFunction::RemoveListener},
    {"show", &GASMouseCtorFunction::Show},
    {"hide", &GASMouseCtorFunction::Hide},
    {0, 0}};

// FUNCTION: 0x009C0940 GASPrototype<GASMouse,GASEnvironment>::~GASPrototype
template GASPrototype<GASMouse, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASMouse>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasMouseFunctionTable, prototype);
}

// FUNCTION: 0x009C0A90
GASFunctionRef GASMouseCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASMouseCtorFunction(&sc, pgc->GetMovieRoot()));
    GPtr<GASObject> proto = *new GASMouseProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Mouse, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Mouse), GASValue(ctor));
    return ctor;
}

const GASNameFunction g_gasMouseFunctionTable[] = {{"addListener", &GASSoundProto::GetTransform},
                                                   {"removeListener", &GASSoundProto::GetTransform},
                                                   {"show", &GASSoundProto::GetTransform},
                                                   {"hide", &GASSoundProto::GetTransform},
                                                   {0, 0}};
