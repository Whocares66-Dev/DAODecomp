#include "GFxResource.h"
class ScaleformState {
public:
 char pad[0x15]; unsigned char unk15; char pad16[0x12]; int pos, end; char pad30[4]; unsigned char* data;
 __forceinline unsigned short Read16() { unsigned short v = data[pos] | (data[pos+1] << 8); pos += 2; return v; }
 bool FUN_00915C40(int); void FUN_009165C0(float*); bool FUN_00915AF0();
};
struct ResourceEntry { int type; GFxResource* resource; };
struct ResourceKey { unsigned value; ResourceKey(unsigned v) : value(v) {} };
class ResourceTable { public: bool FUN_0091A880(ResourceEntry*, ResourceKey); };
class Holder : public GFxResource { public: void FUN_009100F0(float*); void FUN_00910130(float*); };
struct Context { char pad[0x1c]; char log[12]; ResourceTable* table; char pad2c[4]; ScaleformState stream; char pad64[0x310-0x30-sizeof(ScaleformState)]; ScaleformState* current; };
void FUN_009105B0(char*, const char*, ...);
void FUN_009105E0(char*, const char*, ...);
// Reads a scaling grid and applies it to a matching resource.
// FUNCTION: 0x009113E0
void __stdcall FUN_009113E0(Context* ctx, int unused) {
 ScaleformState* s = ctx->current;
 if (!s) s = &ctx->stream;
 s->unk15 = 0;
 if (s->end - s->pos < 2) s->FUN_00915C40(2);
 unsigned id = s->Read16();
 float rect[4];
 s->FUN_009165C0(rect);
 if (s->FUN_00915AF0()) FUN_009105E0(ctx->log, "Scale9GridLoader, id=%d, x=%d, y=%d, w=%d, h=%d\n", id, (int)rect[0], (int)rect[1], (int)rect[2], (int)rect[3]);
 if (rect[0] >= rect[2]) { FUN_009105B0(ctx->log, "Scale9Grid has negative width %f\n", (rect[2]-rect[0])/20.0); return; }
 if (rect[1] >= rect[3]) { FUN_009105B0(ctx->log, "Scale9Grid has negative height %f\n", (rect[3]-rect[1])/20.0); return; }
 ResourceEntry entry = {0, 0};
 if (ctx->table->FUN_0091A880(&entry, id)) {
  if (entry.type) return;
  Holder* h = (Holder*)entry.resource;
  if (!h) return;
  if ((h->GetResourceTypeCode() & 0xff00) == 0x8400) h->FUN_00910130(rect);
  else if ((h->GetResourceTypeCode() & 0xff00) == 0x8100) h->FUN_009100F0(rect);
 }
 if (!entry.type && entry.resource) entry.resource->Release();
}


