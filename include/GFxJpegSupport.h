#pragma once
// The game's jpeg support state (not in the SDK: GFxState::State_JpegSupport =
// 0x1C). Its constructor 0x00510E80 stores the state type and then calls
// FUN_0041B810 on the global g_jpegSystemInstance; the vftable has five slots after the
// destructor, whose bodies are not named yet.
#include "GFxState.h"

class GFile;
class GImage;
class GJPEGInput;

// Abstract in the game (RTTI .?AVGFxJpegSupportBase@@ between GFxState and
// GFxJpegSupport): its constructor, inline in every user, stores no vftable.
class __declspec(novtable) GFxJpegSupportBase : public GFxState
{
  public:
    GFxJpegSupportBase() : GFxState(State_JpegSupport)
    {
    }
};

class GFxJpegSupport : public GFxJpegSupportBase
{
  public:
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(GFile *pin); // 0x0090CB10
    virtual GImage *ReadJpeg(GFile *pin);                     // 0x0090CB00
    virtual GImage *ReadSwfJpeg2(GFile *pin);                 // 0x0090CBE0
    virtual GImage *ReadSwfJpeg2WithTables(GJPEGInput *);     // 0x0090CB20
    virtual GImage *ReadSwfJpeg3(GFile *pin);                 // 0x0090CC40
    GFxJpegSupport();
};
