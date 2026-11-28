#ifndef INC_GFXTIMERS_H
#define INC_GFXTIMERS_H

#include "GFxLog.h"
#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GTimer.h"

class GASIntervalTimer : public GNewOverrideBase
{
    GASFunctionRef Function;
    GWeakPtr<GASObject> Object;
    GWeakPtr<GFxASCharacter> Character;
    GASString MethodName;
    GASValueArray Params;
    int Interval;
    Float InvokeTime;
    int Id;
    GPtr<GFxCharacterHandle> LevelHandle;
    bool Active;
    bool Timeout;

    Float GetNextInterval(Float currentTime, Float frameTime) const;

  public:
    GASIntervalTimer(const GASFunctionRef &function, GASStringContext *psc);
    GASIntervalTimer(GASObject *object, const GASString &methodName);
    GASIntervalTimer(GFxASCharacter *character, const GASString &methodName);

    void Start(GFxMovieRoot *proot);
    bool Invoke(GFxMovieRoot *proot, Float frameTime);
    inline bool IsActive() const
    {
        return Active;
    }
    void Clear();
    inline Float GetNextInvokeTime() const
    {
        return InvokeTime;
    }

    inline void SetId(int idArg)
    {
        Id = idArg;
    }
    inline int GetId() const
    {
        return Id;
    }

    static void SetInterval(const GASFnCall &fn);
    static void ClearInterval(const GASFnCall &fn);

    static void SetTimeout(const GASFnCall &fn);
    static void ClearTimeout(const GASFnCall &fn);
};

#endif
