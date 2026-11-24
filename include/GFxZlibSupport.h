#pragma once
#include "GFxState.h"

#include <new>

struct GFxStream { char pad[0x15]; unsigned char unk15; char pad16[0x12]; int unk28; int unk2C; int unk30; unsigned char* unk34; };

// Abstract in the game: its constructor (inline in every user) stores no vftable.
class __declspec(novtable) GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase() : GFxState(State_ZlibSupport) {} };
class GFxZlibSupport : public GFxZlibSupportBase {
public:
    virtual void* vfunction2(int arg);
    virtual void FUN_0090CDE0(GFxStream*, unsigned char*, unsigned);
};


#include "GFxSharedState.h"
inline void GFxSharedState::SetZlibSupport(GFxZlibSupportBase* pzlib) { SetState(GFxState::State_ZlibSupport, pzlib); }
