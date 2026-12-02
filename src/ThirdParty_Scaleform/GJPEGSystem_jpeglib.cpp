#include "gfx/GRefCount.h"
#include "GJPEGSystem_jpeglib.h"

// From src/ThirdParty_Scaleform/0x0090AB50_FUN_0090AB50.cpp
// FUNCTION: 0x0090AB50
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize)
{
    GJPEGInputImpl_jpeglib *p = (GJPEGInputImpl_jpeglib *)GMemory::Alloc(0x310);
    if (p)
    {
        return new (p) GJPEGInputImpl_jpeglib(0, pbuffer, bufSize);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090AD00_FUN_0090AD00.cpp
// FUNCTION: 0x0090AD00
GJPEGInput *GJPEGSystem_jpeglib::CreateInput(GFile *file)
{
    if (file && (unsigned char)file->IsValid())
    {
        void *p = GMemory::Alloc(0x310);
        if (p)
            return new (p) GJPEGInputImpl_jpeglib(file);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090AD40_FUN_0090AD40.cpp
// FUNCTION: 0x0090AD40
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(GFile *file)
{
    if (file && (unsigned char)file->IsValid())
    {
        void *p = GMemory::Alloc(0x310);
        if (p)
            return new (p) GJPEGInputImpl_jpeglib(0, file);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090B040_FUN_0090B040.cpp
// FUNCTION: 0x0090B040
GJPEGOutput *GJPEGSystem_jpeglib::CreateOutput(GFile *file, int width, int height, int quality)
{
    if (file && file->IsWritable())
    {
        void *p = GMemory::Alloc(0x1f8);
        if (p)
            return ::new (p) GJPEGOutputImpl_jpeglib(file, width, height, quality);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090B090_FUN_0090B090.cpp
// FUNCTION: 0x0090B090
GJPEGOutput *GJPEGSystem_jpeglib::CreateOutput(GFile *stream)
{
    if (stream && stream->IsWritable())
        return new GJPEGOutputImpl_jpeglib(stream);
    return 0;
}

GJPEGSystem_jpeglib *MakeGJPEGSystem_jpeglib()
{
    return new GJPEGSystem_jpeglib;
}
