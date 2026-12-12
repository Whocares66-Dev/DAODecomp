#pragma once
#include "../GFxSharedState.h"

class GASGlobalContext;
class GASStringContext;
class GFxString;

// InitExtensions (0x0094E020) calls slot 3. Slots 1 and 2 are still unidentified.
class GFxExtensionState : public GFxState
{
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;

  public:
    virtual void Init(GASGlobalContext *pglobalContext, GASStringContext *psc) = 0;
};

inline GFxExtensionState *GFxSharedState::GetExtensionStateAddRef() const
{
    return static_cast<GFxExtensionState *>(GetStateAddRef(GFxState::State_Extension));
}

// The ActionScript timer and random number generator use this stream for record and playback.
class GFxTestStreamState : public GFxState
{
  public:
    UInt32 TestStatus;
    virtual void GetParameter(const char *name, GFxString *val) = 0;
    virtual void SetParameter(const char *name, const char *val) = 0;
};
