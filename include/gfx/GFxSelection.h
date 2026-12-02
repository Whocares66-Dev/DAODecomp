#ifndef INC_GFXSELECTION_H
#define INC_GFXSELECTION_H

#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GFxPlayerImpl.h"

class GASAsBroadcaster;
class GASAsBroadcasterProto;
class GASAsBroadcasterCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASSelection : public GASObject
{
  protected:
    void commonInit(GASEnvironment *penv);

    static void DoTransferFocus(const GASFnCall &fn);

  public:
    GASSelection(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASSelection(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASSelection(GASEnvironment *penv);

    static void QueueSetFocus(GASEnvironment *penv, GFxASCharacter *pNewFocus, GFxFocusMovedType fmt);
    static void BroadcastOnSetFocus(GASEnvironment *penv, GFxASCharacter *pOldFocus, GFxASCharacter *pNewFocus);
};

class GASSelectionProto : public GASPrototype<GASSelection>
{
  public:
    GASSelectionProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

class GASSelectionCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

    static void GetFocus(const GASFnCall &fn);
    static void SetFocus(const GASFnCall &fn);
    static void SetSelection(const GASFnCall &fn);
    static void GetCaretIndex(const GASFnCall &fn);
    static void GetBeginIndex(const GASFnCall &fn);
    static void GetEndIndex(const GASFnCall &fn);

    static void CaptureFocus(const GASFnCall &fn); // 0x009BE990
    static void MoveFocus(const GASFnCall &fn);    // 0x009BEA70

  public:
    GASSelectionCtorFunction(GASStringContext *psc); // 0x009BE450

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009BF360

    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *pval);
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
};

#endif
