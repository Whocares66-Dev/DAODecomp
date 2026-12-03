#include "gfx/GFxPlayerImpl.h"

struct GFxState1B : public GFxState
{
    virtual void v1();
    virtual void v2();
    virtual void Init(GASGlobalContext *pglobalContext, GASStringContext *psc);
};

struct GFxSharedStateBagView
{
    char pad0[0x10];
    GFxSharedState bag;
};

// From src/ThirdParty_Scaleform/0x0094E020_FUN_0094E020.cpp
// FUNCTION: 0x0094E020
void GFxMovieRoot::InitExtensions()
{
    GASStringContext sc;
    sc.pContext = pGlobalContext;
    GFxSharedState *a = &reinterpret_cast<GFxSharedStateBagView *>(pSharedState.GetPtr())->bag;
    sc.SWFVersion = 8;
    GFxState1B *pstate = static_cast<GFxState1B *>(a->GetStateAddRef(static_cast<GFxState::StateType>(0x1B)));
    if (pstate)
    {
        pstate->Init(pGlobalContext, &sc);
        pstate->Release();
    }
}
