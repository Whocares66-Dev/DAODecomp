#include "gfx/GRefCount.h"
#include "GFxZlibSupport.h"
#include "gfx/GFxStream.h"
// The two verified headers publish different reference-count base declarations.
// Keep the support class's original bases and isolate the file header's bases.
#include "GZLibFile.h"

struct ZStream
{
    unsigned char *next_in;
    unsigned avail_in;
    unsigned total_in;
    unsigned char *next_out;
    unsigned avail_out;
    unsigned total_out;
    char *msg;
    void *state;
    void *zalloc;
    void *zfree;
    void *opaque;
    int data_type;
    unsigned adler;
    unsigned reserved;
};

int __cdecl inflateInit_(void *, const char *, int);

int __cdecl inflate(void *, int);

int __cdecl inflateEnd(void *);

// From src/ThirdParty_Scaleform/0x0090CD80_FUN_0090CD80.cpp
// FUNCTION: 0x0090CD80
void *GFxZlibSupport::vfunction2(int arg)
{
    GZLibFile *p = (GZLibFile *)GMemory::Alloc(0x14);
    if (p)
    {
        GRefCountBaseImpl::InitNewRefCountMem(p);
        return ::new (p) GZLibFile((FileState *)arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090CDE0_FUN_0090CDE0.cpp
// FUNCTION: 0x0090CDE0
void GFxZlibSupport::InflateWrapper(GFxStream *pin, unsigned char *pbuffer, unsigned bufferSize)
{
    unsigned char b;
    ZStream z;
    z.zalloc = 0;
    z.zfree = 0;
    z.opaque = 0;
    z.next_in = 0;
    z.avail_in = 0;
    z.next_out = pbuffer;
    z.avail_out = bufferSize;
    int result = inflateInit_(&z, "1.2.3", 0x38);
    if (result != 0)
    {
        pin->LogError("Error: GFx_InflateWrapper() InflateInit() returned %d\n", result);
        return;
    }
    do
    {
        b = pin->ReadU8();
        z.next_in = &b;
        z.avail_in = 1;
        result = inflate(&z, 2);
        if (result == 1)
            break;
    } while (result == 0);
    if (result != 1)
        pin->LogError("Error: GFx_InflateWrapper() Inflate() returned %d\n", result);
    result = inflateEnd(&z);
    if (result != 0)
        pin->LogError("Error: GFx_InflateWrapper() InflateEnd() return %d\n", result);
}

void ConstructGFxZlibSupport(GFxZlibSupport *p)
{
    ::new (p) GFxZlibSupport;
}
void ConstructGFxState(GFxState *p)
{
    ::new (p) GFxState;
}
