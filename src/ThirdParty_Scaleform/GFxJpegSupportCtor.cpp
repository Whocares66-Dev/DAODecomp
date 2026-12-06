#include "GFxJpegSupport.h"
#include "gfx/GJPEGUtil.h"
#include "GJPEGSystem_jpeglib.h"

// The jpeglib-based system this state installs (defined in GJPEGUtil.cpp).
extern GJPEGSystem_jpeglib g_jpegSystemInstance; // the JPEG system GFxJpegSupport installs

// FUNCTION: 0x00510E10 GFxState::GFxState

// FUNCTION: 0x00510E70 GFxState::~GFxState

// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport()
{
    GJPEGSystem::SetSystem(&g_jpegSystemInstance);
}
