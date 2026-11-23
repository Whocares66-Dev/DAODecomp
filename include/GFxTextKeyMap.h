#pragma once
#define DAO_GFX_STATE_INLINE_CONSTRUCTOR
#include "GFxState.h"

class GFxTextKeyMap : public GFxState {
public:
    virtual ~GFxTextKeyMap();
    GFxTextKeyMap();
    volatile int unk14, unk18, unk1C;
};

