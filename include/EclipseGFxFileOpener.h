#pragma once
#include "gfx/GRefCount.h"
#include "GFxFileOpener.h"
#include "GUI/ScaleformResourceFile.h"

class EclipseGFxFileOpener : public GFxFileOpener
{
  public:
    virtual GFile *OpenFile(const char *file);
};
