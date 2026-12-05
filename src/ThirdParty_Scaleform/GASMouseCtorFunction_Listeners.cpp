// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"
#include "gfx/GFxSprite.h"
#include "GFxUserEventHandler.h"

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

// FUNCTION: 0x00936D30 std::garray_base<GWeakPtr<GRefCountBaseImpl> >::remove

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

// FUNCTION: 0x009BF4E0 GFxASMouseListener::`scalar deleting destructor'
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
// FUNCTION: 0x00920130 TwipsToPixels<double>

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
