#pragma once
#include "GFxState.h"

class GFxExternalInterface : public GFxState { public: GFxExternalInterface(); };

class EclipseGFxExternalInterface : public GFxExternalInterface {
public:
    virtual void Callback(int a, int b, int c, int d);
};

