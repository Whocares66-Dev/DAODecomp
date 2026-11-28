#pragma once
#include "GFxImageLoader.h"

class EclipseGFxImageLoader : public GFxImageLoader
{
  public:
    virtual GImageInfoBase *LoadImage(const char *purl);
};
