// FLAGS: /O2 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxFunction.h"
#include "gfx/GASKeyAsObject.h"
#include "gfx/GFxArray.h"

// FUNCTION: 0x00934200
bool GASKeyAsObject::IsKeyDown(int codeArg)
{
    GPtr<GFxKeyboardState> keyboardVar = Keyboard;
    if (keyboardVar)
    {
        return keyboardVar->IsKeyDown(codeArg);
    }
    return false;
}

// FUNCTION: 0x00934280
bool GASKeyAsObject::IsKeyToggled(int codeArg)
{
    GPtr<GFxKeyboardState> keyboardVar = Keyboard;
    if (keyboardVar)
    {
        return keyboardVar->IsKeyToggled(codeArg);
    }
    return false;
}

// FUNCTION: 0x00934320
void GASKeyAsObject::KeyIsDown(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsDown needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyDown(codeVar));
}

// FUNCTION: 0x00934380
void GASKeyAsObject::KeyIsToggled(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsToggled needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyToggled(codeVar));
}

// FUNCTION: 0x00937BC0
void GASKeyAsObject::AddListener(GRefCountBaseImpl *ref, GASObjectInterface *listener)
{
    CleanupListeners();
    for (UPInt i = 0, count = Listeners.size(); i < count; ++i)
    {
        if (Listeners[i] == listener)
            return;
    }
    Listeners.push_back(listener);
    ListenerWeakRefs.push_back(ref);
}

// FUNCTION: 0x00938AC0
void GASKeyAsObject::NotifyListeners(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg,
                                     int eventIdArg)
{
    LastKeyCode = codeArg;
    LastAsciiCode = asciiArg;
    LastWcharCode = wcharCodeArg;

    if (Listeners.size() > 0)
    {
        GTL::garray<GWeakPtr<GRefCountBaseImpl> > listenerWeakRefsVar = ListenerWeakRefs;
        GTL::garray<GASObjectInterface *> listenersVar = Listeners;

        UPInt iVar;
        UPInt nVar = listenersVar.size();
        for (iVar = 0; iVar < nVar; iVar++)
        {
            GPtr<GRefCountBaseImpl> listernerRefVar = listenerWeakRefsVar[iVar];

            if (listernerRefVar)
            {
                GASValue methodVar;
                GASObjectInterface *listenerVar = listenersVar[iVar];
                GASStringContext *sctempVar = scArg;
                if (listenerVar->IsASCharacter())
                    sctempVar = listenerVar->ToASCharacter()->GetASEnvironment()->GetSC();

                if (listenerVar && listenerVar->GetMemberRaw(
                                       sctempVar, GFxEventId(UByte(eventIdArg)).GetFunctionName(sctempVar), &methodVar))
                {
                    GAS_Invoke(methodVar, NULL, listenerVar, NULL, 0, 0, NULL);
                }
            }
        }
    }
}

// FUNCTION: 0x00939F00
GASKeyAsObject::GASKeyAsObject(GFxKeyboardState *keyboard)
    : LastKeyCode(0), LastAsciiCode(0), LastWcharCode(0), Keyboard(keyboard)
{
    pDelegateKeyListener = *new KeyListener(this);
}

// FUNCTION: 0x00939FD0 GASKeyAsObject::~GASKeyAsObject

// FUNCTION: 0x0093BD90
bool GASKeyAsObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (penv && name == penv->GetBuiltin(GASBuiltin__listeners))
    {
        GPtr<GASArrayObject> arrayObj = *static_cast<GASArrayObject *>(
            penv->OperatorNew(penv->GetGC()->pGlobal, penv->GetBuiltin(GASBuiltin_Array)));
        if (arrayObj)
        {
            for (UPInt i = 0, n = Listeners.size(); i < n; ++i)
            {
                GPtr<GRefCountBaseImpl> listenerRef = ListenerWeakRefs[i];
                if (listenerRef)
                {
                    GASObjectInterface *listener = Listeners[i];
                    GASValue listenerVal;
                    if (!listener->IsASCharacter())
                    {
                        GASObject *pobj = static_cast<GASObject *>(listener);
                        listenerVal.SetAsObject(pobj);
                    }
                    else
                        listenerVal.SetAsCharacter(listener->ToASCharacter());
                    arrayObj->PushBack(listenerVal);
                }
            }
        }
        val->SetAsObject(arrayObj);
    }
    return GASObject::GetMember(penv, name, val);
}

// FUNCTION: 0x0093A060
GASObject *GASKeyAsObject::CreateGlobalObject(GASStringContext *scArg, GFxMovieRoot *rootArg)
{

    GPtr<GFxKeyboardState> keyboardVar = rootArg->pKeyboardState;
    GASKeyAsObject *keyObjVar = new GASKeyAsObject(keyboardVar);

#define KEY_CONST(kname, key) keyObjVar->SetConstMemberRaw(scArg, #kname, GFxKey::key)
    KEY_CONST(BACKSPACE, Backspace);
    KEY_CONST(CAPSLOCK, CapsLock);
    KEY_CONST(CONTROL, Control);
    KEY_CONST(DELETEKEY, Delete);
    KEY_CONST(DOWN, Down);
    KEY_CONST(END, End);
    KEY_CONST(ENTER, Return);
    KEY_CONST(ESCAPE, Escape);
    KEY_CONST(HOME, Home);
    KEY_CONST(INSERT, Insert);
    KEY_CONST(LEFT, Left);
    KEY_CONST(PGDN, PageDown);
    KEY_CONST(PGUP, PageUp);
    KEY_CONST(RIGHT, Right);
    KEY_CONST(SHIFT, Shift);
    KEY_CONST(SPACE, Space);
    KEY_CONST(TAB, Tab);
    KEY_CONST(UP, Up);
#undef KEY_CONST

    keyObjVar->SetConstMemberRaw(scArg, "addListener", &GASKeyAsObject::KeyAddListener);
    keyObjVar->SetConstMemberRaw(scArg, "getAscii", &GASKeyAsObject::KeyGetAscii);
    keyObjVar->SetConstMemberRaw(scArg, "getCode", &GASKeyAsObject::KeyGetCode);
    keyObjVar->SetConstMemberRaw(scArg, "isDown", &GASKeyAsObject::KeyIsDown);
    keyObjVar->SetConstMemberRaw(scArg, "isToggled", &GASKeyAsObject::KeyIsToggled);
    keyObjVar->SetConstMemberRaw(scArg, "removeListener", &GASKeyAsObject::KeyRemoveListener);

    keyboardVar->AddListener(keyObjVar->GetDelegateListener());

    return keyObjVar;
}

// FUNCTION: 0x00935740 std::garray_base<GWeakPtr<GRefCountBaseImpl>,std::garray<GWeakPtr<GRefCountBaseImpl> > >::operator=
