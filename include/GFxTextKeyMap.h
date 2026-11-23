#pragma once
#include "GFxState.h"

__if_exists(GFxState) {
    __declspec(nothrow) __forceinline GFxState::GFxState(int stateType = 0x18) {
        unk10 = stateType;
        SetRefCountMode(1);
    }
}

// The editor-kit includer places the canonical state header in StateHeader.
__if_not_exists(GFxState) {
    using StateHeader::GFxState;
}

class GFxTextKeyMap : public GFxState {
public:
    virtual ~GFxTextKeyMap();
    GFxTextKeyMap();
    volatile int unk14, unk18, unk1C;
};


