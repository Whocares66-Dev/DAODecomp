#ifndef INC_GASKEYASOBJECT_H
#define INC_GASKEYASOBJECT_H

#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GFxPlayerImpl.h"

class GASKeyAsObject : public GASObject
{
  protected:
    GTL::garray<GWeakPtr<GRefCountBaseImpl> > ListenerWeakRefs;
    GTL::garray<GASObjectInterface *> Listeners;

    int LastKeyCode;
    UByte LastAsciiCode;
    UInt32 LastWcharCode;
    GWeakPtr<GFxKeyboardState> Keyboard;

    class KeyListener : public GFxKeyboardState::IListener
    {
        GASKeyAsObject *pOwner;

      public:
        KeyListener(GASKeyAsObject *ownerArg)
        {
            pOwner = ownerArg;
        }

        virtual void OnKeyDown(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->NotifyListeners(scArg, codeArg, asciiArg, wcharCodeArg, GFxEventId::Event_KeyDown);
        }
        virtual void OnKeyUp(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->NotifyListeners(scArg, codeArg, asciiArg, wcharCodeArg, GFxEventId::Event_KeyUp);
        }
        virtual void Update(int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->Update(codeArg, asciiArg, wcharCodeArg);
        }
    };

    GPtr<KeyListener> pDelegateKeyListener;

  public:
    GASKeyAsObject(GFxKeyboardState *keyArg); // 0x00939F00

    virtual bool GetMember(GASEnvironment *env, const GASString &name, GASValue *value); // 0x0093BD90

    ObjectType GetObjectType() const
    {
        return Object_Key;
    }

    KeyListener *GetDelegateListener() const
    {
        return pDelegateKeyListener;
    }

    void Update(int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
    {
        LastKeyCode = codeArg;
        LastAsciiCode = asciiArg;
        LastWcharCode = wcharCodeArg;
    }

    void NotifyListeners(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg,
                         int eventIdArg); // 0x00938AC0

    bool IsKeyDown(int codeArg);
    bool IsKeyToggled(int codeArg);
    void CleanupListeners(); // 0x00937A90
    void AddListener(GRefCountBaseImpl *refArg, GASObjectInterface *listenerArg);
    void RemoveListener(GASObjectInterface *listenerArg);
    void RemoveListener(GRefCountBaseImpl *refArg, GASObjectInterface *listenerArg); // 0x00937C70

    inline int GetLastKeyCode() const
    {
        return LastKeyCode;
    }
    inline int GetLastAsciiCode() const
    {
        return LastAsciiCode;
    }
    inline UInt32 GetLastWcharCode() const
    {
        return LastWcharCode;
    }

    static void KeyAddListener(const GASFnCall &fnArg); // 0x00937D70
    static void KeyGetAscii(const GASFnCall &fnArg);    // 0x009305A0
    static void KeyGetCode(const GASFnCall &fnArg);     // 0x009305D0
    static void KeyIsDown(const GASFnCall &fnArg);
    static void KeyIsToggled(const GASFnCall &fnArg);
    static void KeyRemoveListener(const GASFnCall &fnArg); // 0x00937E20
    static GASObject *CreateGlobalObject(GASStringContext *scArg, GFxMovieRoot *rootArg);
};

#endif
