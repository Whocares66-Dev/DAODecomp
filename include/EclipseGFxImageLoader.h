#pragma once
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {};
class GFxImageLoader : public GFxState {
public:
    virtual void LoadImage(int arg) = 0;
};
class EclipseGFxImageLoader : public GFxImageLoader {
public:
    virtual void LoadImage(int arg);
};
