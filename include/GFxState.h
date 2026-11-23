#pragma once
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    virtual ~GFxState() throw();
    GFxState(int stateType);
};




