#ifndef INC_GFXMOUSE_H
#define INC_GFXMOUSE_H

#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GFxPlayerImpl.h"
#include "GFxObjectProto.h"

class GASAsBroadcaster;
class GASAsBroadcasterProto;
class GASAsBroadcasterCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASMouse : public GASObject
{
  protected:
    void commonInit(GASEnvironment *penv);

  public:
    GASMouse(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASMouse(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASMouse(GASEnvironment *penv);
};

class GASMouseProto : public GASPrototype<GASMouse>
{
  public:
    GASMouseProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

class GASMouseCtorFunction : public GASCFunctionObject, public GFxASMouseListener
{
    void CleanupListeners();
    void NotifyListeners(GASEnvironment *penv, UInt mouseIndex, GASBuiltinType eventName,
                         const GASString *ptargetName = 0, UInt button = 0,
                         int delta = 0) const; // 0x009C0300
  protected:
    enum
    {
        Mouse_LEFT = 1,
        Mouse_RIGHT = 2,
        Mouse_MIDDLE = 3
    };

    GTL::garray<GWeakPtr<GRefCountBaseImpl> > ListenerWeakRefs;
    GTL::garray<GASObjectInterface *> Listeners;
    GASFunctionRef SetCursorTypeFunc;
    bool MouseExtensions;

    virtual void OnMouseMove(GASEnvironment *penv, UInt mouseIndex) const;
    virtual void OnMouseDown(GASEnvironment *penv, UInt mouseIndex, UInt button, GFxASCharacter *ptarget) const;
    virtual void OnMouseUp(GASEnvironment *penv, UInt mouseIndex, UInt button, GFxASCharacter *ptarget) const;
    virtual void OnMouseWheel(GASEnvironment *penv, UInt mouseIndex, int sdelta, GFxASCharacter *ptarget) const;
    virtual bool IsEmpty() const
    {
        return Listeners.size() == 0;
    }

    static const GASNameFunction StaticFunctionTable[];

    static void AddListener(const GASFnCall &fn);
    static void RemoveListener(const GASFnCall &fn);
    static void Hide(const GASFnCall &fn);
    static void Show(const GASFnCall &fn);

    static void SetCursorType(const GASFnCall &fn);

    static void GetTopMostEntity(const GASFnCall &fn);
    static void GetPosition(const GASFnCall &fn);     // 0x009BFA00
    static void GetButtonsState(const GASFnCall &fn); // 0x009BF500

  public:
    GASMouseCtorFunction(GASStringContext *psc, GFxMovieRoot *proot);

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009C0A90

    // True when SetCursorTypeFunc is no longer the built-in Mouse.setCursorType.
    bool HasOverriddenSetCursorType() const; // 0x009BFD20

    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());

    // 0x009BF6E0, cdecl with three arguments: the mouse index goes to the cursor
    // event's MouseIndex.
    static bool SetCursorType(GFxMovieRoot *proot, UInt mouseIndex, UInt cursorType);
};

#endif
