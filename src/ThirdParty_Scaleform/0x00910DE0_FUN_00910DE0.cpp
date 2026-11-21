#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
class GMemory { public: static void __stdcall Free(void*); };

struct ResourceEntry { int unk0; GFxResource* resource; };
struct ResourceKey { unsigned value; __forceinline ResourceKey(unsigned v) : value(v) {} };
class ResourceTable { public: bool FUN_0091A880(ResourceEntry*, ResourceKey); void FUN_0091D640(void*, ResourceKey, ResourceEntry*); };
struct Object { void* data; Object* FUN_0090F2A0(const char*); };
struct Stream { char pad[0x15]; char unk15; char pad16[0x12]; int pos; int end; int unk30; unsigned char* data; void FUN_00915C40(int); };
struct Context { char pad[0x1c]; char log[12]; ResourceTable* table; char pad2[4]; Stream stream; char pad3[0x310-0x30-sizeof(Stream)]; Stream* active; void* FUN_00910170(); };
class Reader { public: char* FUN_009169A0(); };
void FUN_009105E0(char*, const char*, ...);
void FUN_00910580(char*, const char*, ...);
__forceinline unsigned short ReadU16(Stream* s) {
 s->unk15 = 0;
 if (s->end - s->pos < 2) s->FUN_00915C40(2);
 int pos = s->pos;
 unsigned short v = (s->data[pos+1] << 8) | s->data[pos];
 s->pos = pos + 2;
 return v;
}
// Reads and registers exported resource names from the stream.
// FUNCTION: 0x00910DE0
void __stdcall FUN_00910DE0(Context* ctx, int unused) {
 unsigned short raw = ReadU16(ctx->active ? ctx->active : &ctx->stream);
 char* log = ctx->log;
 unsigned count = raw;
 FUN_009105E0(log, "  export: count = %d\n", count);
 if (count > 0) {
 unsigned remaining = count;
 do {
  unsigned short id = ReadU16(ctx->active ? ctx->active : &ctx->stream);
  char* name = ((Reader*)ctx->FUN_00910170())->FUN_009169A0();
  FUN_009105E0(ctx->log, "  export: id = %d, name = %s\n", id, name);
  ResourceEntry entry; entry.unk0 = 0; entry.resource = 0;
  if (ctx->table->FUN_0091A880(&entry, id)) {
   Object obj;
   Object* result = obj.FUN_0090F2A0(name);
   ctx->table->FUN_0091D640(result, id, &entry);
   void* data = obj.data;
   if (InterlockedExchangeAdd((LONG*)((char*)data + 8), -1) - 1 == 0) GMemory::Free(data);
  } else FUN_00910580(ctx->log, "Export error: don't know how to export GFxResource '%s'\n", name);
  GMemory::Free(name);
  if (!entry.unk0 && entry.resource) entry.resource->Release();
 } while (--remaining);
 }
}
