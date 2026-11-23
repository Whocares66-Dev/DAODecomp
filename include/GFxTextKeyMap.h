#pragma once
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    __forceinline GFxState() throw() : unk10(0x18) { SetRefCountMode(1); }
    virtual ~GFxState() throw();
};

class GFxTextKeyMap : public GFxState {
public:
    virtual ~GFxTextKeyMap();
    GFxTextKeyMap();
    volatile int unk14, unk18, unk1C;
};


