#pragma once
#include "GFxState.h"

class GFxImageLoader : public GFxState {
public:
    virtual void LoadImage(int arg) = 0;
};
class EclipseGFxImageLoader : public GFxImageLoader {
public:
    virtual void LoadImage(int arg);
};
