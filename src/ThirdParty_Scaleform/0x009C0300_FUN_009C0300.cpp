// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"
#include "gfx/GFxSprite.h"

template<> inline __declspec(noinline) Double TwipsToPixels<Double>(Double x) { return Double((x) / Double(20.)); }
template<> inline GWeakPtr<GRefCountBaseImpl>::operator GPtr<GRefCountBaseImpl>() { CheckProxy(); return GPtr<GRefCountBaseImpl>(pObject); }
template<> inline __declspec(noinline) void GASEnvironment::Push<Double>(const Double& val) { Stack.Push(val); }
template<> inline __declspec(noinline) void GASEnvironment::Push<int>(const int& val) { Stack.Push(val); }
template<> inline __declspec(noinline) void GASEnvironment::Push<GASValue::type>(const GASValue::type& val) { Stack.Push(val); }
template<> inline __declspec(noinline) void GASEnvironment::Push<GASString>(const GASString& val) { Stack.Push(val); }

// Dispatches mouse listener callbacks (onMouseMove, onMouseDown, onMouseUp, onMouseWheel).
// FUNCTION: 0x009C0300
void GASMouseCtorFunction::NotifyListeners(GASEnvironment *penv, UInt mouseIndex, GASBuiltinType eventName, const GASString* ptargetName, UInt button, int delta) const
{
    if (Listeners.size() > 0)
    {
        GTL::garray<GWeakPtr<GRefCountBaseImpl> > listenerWeakRefs = ListenerWeakRefs;
        GTL::garray<GASObjectInterface*> listeners = Listeners;

        UPInt i;
        UPInt n = listeners.size();
        for (i = 0; i < n; i++)
        {
            GPtr<GRefCountBaseImpl> listenerRef = listenerWeakRefs[i];
            if (listenerRef)
            {
                GASValue method;
                GASObjectInterface* listener = listeners[i];
                GASEnvironment* penvtemp = penv;
                if (listener->IsASCharacter())
                    penvtemp = listener->ToASCharacter()->GetASEnvironment();

                GASStringContext* psc = penvtemp->GetSC();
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
                        const GFxMouseState* pms = penv->GetMovieRoot()->GetMouseState(mouseIndex);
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
