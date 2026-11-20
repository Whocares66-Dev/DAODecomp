struct ZStream { unsigned char* next_in; unsigned avail_in; unsigned total_in; unsigned char* next_out; unsigned avail_out; unsigned total_out; char* msg; void* state; void* zalloc; void* zfree; void* opaque; int data_type; unsigned adler; unsigned reserved; };
struct GFxStream { char pad[0x15]; unsigned char unk15; char pad16[0x12]; int unk28; int unk2C; int unk30; unsigned char* unk34; };
int __cdecl inflateInit_(void*, const char*, int);
int __cdecl inflate(void*, int);
int __cdecl inflateEnd(void*);
void __cdecl FUN_0090CDB0(GFxStream*, const char*, int);
void __fastcall FUN_00915D20(GFxStream*);
class GFxZlibSupport { public: void FUN_0090CDE0(GFxStream*, unsigned char*, unsigned); };
// Inflates bytes from a stream into the supplied output buffer.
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

