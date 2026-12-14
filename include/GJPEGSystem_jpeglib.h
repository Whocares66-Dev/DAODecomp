#pragma once
#include "GJPEGSystem.h"

// The jpeglib-based jpeg system; its readers and writers are in GJPEGImpl_jpeglib.h.
class GJPEGSystem_jpeglib : public GJPEGSystem
{
  public:
    virtual ~GJPEGSystem_jpeglib()
    {
    }
    virtual GJPEGInput *CreateInput(GFile *pin);                                        // 0x0090AD00
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(GFile *pin);                           // 0x0090AD40
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize);  // 0x0090AB50
    virtual GJPEGOutput *CreateOutput(GFile *pout, int width, int height, int quality); // 0x0090B040
    virtual GJPEGOutput *CreateOutput(GFile *pout);                                     // 0x0090B090
};
