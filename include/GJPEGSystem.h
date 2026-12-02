#pragma once
#include "GRefCountBase.h"

class GFile;
class GJPEGInput;
class GJPEGOutput;

// Creates the jpeg readers and writers (the game installs GJPEGSystem_jpeglib through GFxJpegSupport).
class GJPEGSystem : public GRefCountBase<GJPEGSystem>
{
  public:
    virtual ~GJPEGSystem(); // 0x0041B840
    virtual GJPEGInput *CreateInput(GFile *pin) = 0;
    // slot 3 and slot 2: VC8 lays the overloads out in reverse order
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(GFile *pin) = 0;
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize) = 0;
    // slot 5 and slot 4
    virtual GJPEGOutput *CreateOutput(GFile *pout, int width, int height, int quality) = 0;
    virtual GJPEGOutput *CreateOutput(GFile *pout) = 0;

    // The installed system (0x00C1D9B8): GJPEGInput::Create and the header-only readers go through it.
    static GJPEGSystem *pSystem;
    static void SetSystem(GJPEGSystem *psystem); // 0x0041B810
};
