#include "../../include/GFxZlibSupport.h"
// The two verified headers publish different reference-count base declarations.
// Keep the support class's original bases and isolate the file header's bases.
#define GRefCountBaseImpl GZLibFileRefCountBaseImpl
#define GRefCountBase GZLibFileRefCountBase
#include "GZLibFile.h"
#undef GRefCountBase
#undef GRefCountBaseImpl

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
}

struct ZStream { unsigned char* next_in; unsigned avail_in; unsigned total_in; unsigned char* next_out; unsigned avail_out; unsigned total_out; char* msg; void* state; void* zalloc; void* zfree; void* opaque; int data_type; unsigned adler; unsigned reserved; };

int __cdecl inflateInit_(void*, const char*, int);

int __cdecl inflate(void*, int);

int __cdecl inflateEnd(void*);

void __cdecl FUN_0090CDB0(GFxStream*, const char*, int);

void __fastcall FUN_00915D20(GFxStream*);

// From src/ThirdParty_Scaleform/0x0090CD80_FUN_0090CD80.cpp
// FUNCTION: 0x0090CD80
void* GFxZlibSupport::vfunction2(int arg) {
    GZLibFile* p = (GZLibFile*)GMemory::Alloc(0x14);
    if (p) {
        p->unk04 = 0x56471e89;
        p->unk08 = 0x9fe1234a;
        return new (p) GZLibFile((FileState*)arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090CDE0_FUN_0090CDE0.cpp
// FUNCTION: 0x0090CDE0
void GFxZlibSupport::FUN_0090CDE0(GFxStream* stream, unsigned char* output, unsigned size) {
 unsigned char b;
 ZStream z;
 z.zalloc = 0; z.zfree = 0; z.opaque = 0;
 z.next_in = 0; z.avail_in = 0;
 z.next_out = output; z.avail_out = size;
 int result = inflateInit_(&z, "1.2.3", 0x38);
 if (result != 0) { FUN_0090CDB0(stream, "Error: GFx_InflateWrapper() InflateInit() returned %d\n", result); return; }
 do {
  stream->unk15 = 0;
  if (stream->unk2C - stream->unk28 < 1) FUN_00915D20(stream);
  b = stream->unk34[stream->unk28++];
  z.next_in = &b; z.avail_in = 1;
  result = inflate(&z, 2);
  if (result == 1) break;
 } while (result == 0);
 if (result != 1) FUN_0090CDB0(stream, "Error: GFx_InflateWrapper() Inflate() returned %d\n", result);
 result = inflateEnd(&z);
 if (result != 0) FUN_0090CDB0(stream, "Error: GFx_InflateWrapper() InflateEnd() return %d\n", result);
}

void ConstructGFxZlibSupport(GFxZlibSupport* p) { new (p) GFxZlibSupport; }
void ConstructGFxState(GFxState* p) { new (p) GFxState; }
