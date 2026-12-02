#pragma once
// The game's PNG support state (not in the SDK), the state GFxMovieImageLoadTask
// and the image creator consult when a PNG file is loaded: one virtual after the
// destructor, which decodes the PNG in a file into an image (called at 0x0090C680).
#include "GFxState.h"

class GFile;
class GImage;

class GFxPNGSupport : public GFxState
{
  public:
    virtual GImage *ReadPng(GFile *pin);
};
