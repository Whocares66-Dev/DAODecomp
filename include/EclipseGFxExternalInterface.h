#pragma once
#include "GFxLoaderLayer.h"
#include "gfx/GFxPlayer.h"

class EclipseGFxExternalInterface : public GFxExternalInterface {
public:
    virtual void Callback(GFxMovieView* movieView, const char* methodName, const GFxValue* args, UInt argCount);
};
