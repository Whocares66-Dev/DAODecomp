#include "gfx/GRefCount.h"
#include "GFxZlibSupport.h"
#include "gfx/GFxStream.h"
// The two verified headers publish different reference-count base declarations.
// Keep the support class's original bases and isolate the file header's bases.
#include "GZLibFile.h"

// From src/ThirdParty_Scaleform/0x0090CD80_FUN_0090CD80.cpp
// FUNCTION: 0x0090CD80
GFile *GFxZlibSupport::CreateZlibFile(GFile *in)
{
    GZLibFile *p = (GZLibFile *)GMemory::Alloc(0x14);
    if (p)
    {
        GRefCountBaseImpl::InitNewRefCountMem(p);
        return ::new (p) GZLibFile(in);
    }
    return 0;
}

// FUNCTION: 0x0090CDB0 GFxLogBase<GFxStream>::LogError

// From src/ThirdParty_Scaleform/0x0090CDE0_FUN_0090CDE0.cpp
// FUNCTION: 0x0090CDE0
void GFxZlibSupport::InflateWrapper(GFxStream *pin, unsigned char *pbuffer, unsigned bufferSize)
{
    unsigned char b;
    z_stream z;
    z.zalloc = 0;
    z.zfree = 0;
    z.opaque = 0;
    z.next_in = 0;
    z.avail_in = 0;
    z.next_out = pbuffer;
    z.avail_out = bufferSize;
    int result = inflateInit(&z);
    if (result != Z_OK)
    {
        pin->LogError("Error: GFx_InflateWrapper() InflateInit() returned %d\n", result);
        return;
    }
    do
    {
        b = pin->ReadU8();
        z.next_in = &b;
        z.avail_in = 1;
        result = inflate(&z, Z_SYNC_FLUSH);
        if (result == Z_STREAM_END)
            break;
    } while (result == Z_OK);
    if (result != Z_STREAM_END)
        pin->LogError("Error: GFx_InflateWrapper() Inflate() returned %d\n", result);
    result = inflateEnd(&z);
    if (result != Z_OK)
        pin->LogError("Error: GFx_InflateWrapper() InflateEnd() return %d\n", result);
}
