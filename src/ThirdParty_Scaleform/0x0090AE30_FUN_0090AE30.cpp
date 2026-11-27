// Destructs the JPEG input object; when bit 0 of the flag argument is set, frees the memory through GMemory.
#include "gfx/GMemory.h"

class GJPEGInputImpl_jpeglib {
public:
    ~GJPEGInputImpl_jpeglib();
    GJPEGInputImpl_jpeglib* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0090AE30
GJPEGInputImpl_jpeglib* GJPEGInputImpl_jpeglib::vfunction1(unsigned char flags)
{
    this->GJPEGInputImpl_jpeglib::~GJPEGInputImpl_jpeglib();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
