// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GJPEGSystem_jpeglib.h"

extern "C" void* jpeg_std_error(void* err);
void FUN_0090A640(void* cinfo);
int FUN_0090A5A0(void* state, GJPEGErrorMgr* context);
int FUN_0090A5F0(void* cinfo, GJPEGErrorMgr* owner, int requireImage);
void FUN_0090ABF0(void* out, GFile* pin);

static void* setup_jpeg_err(GJPEGErrorMgr* jerr)
{
    void* ret = jpeg_std_error(jerr);
    jerr->error_exit = FUN_0090A640;
    return ret;
}

// Initializes JPEG decompressor for SWF JPEG2 header-only reading from a GFile stream.
// FUNCTION: 0x0090AC90
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(int, GFile* pin) throw()
{
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (FUN_0090A5A0(&CInfo, &JErr))
    {
        FUN_0090ABF0(&CInfo, pin);
        FUN_0090A5F0(&CInfo, &JErr, 0);
    }
}
