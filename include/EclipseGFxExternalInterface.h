#pragma once
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {
public:

    virtual ~GFxState();
};

class GFxExternalInterface : public GFxState { public: GFxExternalInterface(); };

class EclipseGFxExternalInterface : public GFxExternalInterface {
public:
    virtual void Callback(int a, int b, int c, int d);
};


