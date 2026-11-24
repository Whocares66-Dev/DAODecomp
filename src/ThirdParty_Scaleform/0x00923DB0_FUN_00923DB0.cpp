#include "GFxResource.h"
#include "GFxStream.h"  // verified class header (tools/adopt.py)
struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& r):value(r.value) {} };
struct ResourceEntry { int unk0; GFxResource* unk4; };
class ResourceTable { public: bool FUN_0091A880(ResourceEntry*, ResourceId); };
struct Loader { char pad0[0x1c]; char unk1C[0xc]; ResourceTable* unk28; char pad2c[4]; char unk30[0x2b4-0x30]; char pad2b4[0x310-0x2b4]; GFxStream* unk310; };
__forceinline ResourceTable* Prepare(Loader* l, ResourceEntry* e) { return l->unk28; }
__forceinline bool Lookup(Loader* l, ResourceEntry* e, ResourceId key) { return Prepare(l,e)->FUN_0091A880(e,key); }
extern const char* PTR_DAT_00B499E4[];
void __cdecl FUN_009105E0(char*, const char*, ...);
// Reads text rendering settings and marks a matching resource.
// FUNCTION: 0x00923DB0
void __stdcall FUN_00923DB0(Loader* loader, int unused) {
 GFxStream* s=loader->unk310; if (!s) s=(GFxStream*)loader->unk30;
 unsigned short id=s->ReadU16();
 s=loader->unk310; if (!s) s=(GFxStream*)loader->unk30;
 volatile unsigned flag=s->ReadUInt(2); unsigned grid=s->ReadUInt(3);
 union { unsigned u; float f; } thickness, sharpness;
 thickness.f = s->ReadFloat(); sharpness.f = s->ReadFloat();
 if (s->IsVerboseParse()) {
  FUN_009105E0(loader->unk1C,"CSMTextSettings, id = %d\n",id);
  FUN_009105E0(loader->unk1C,"  FlagType = %s, GridFit = %s\n",(unsigned&)flag == 0 ? "System" : "Internal",PTR_DAT_00B499E4[grid]);
  FUN_009105E0(loader->unk1C,"  Thinkness = %f, Sharpnesss = %f\n",thickness.f,sharpness.f);
 }
 ResourceEntry entry={0,0};
 if (Lookup(loader,&entry,id)) {
  if (entry.unk0) return;
  GFxResource* resource=entry.unk4;
  if (!resource) return;
  if ((resource->GetResourceTypeCode() & 0xff00)==0x8300) *(unsigned short*)((char*)resource+0x50)|=0x400;
  else if ((resource->GetResourceTypeCode() & 0xff00)==0x8200) *((unsigned char*)resource+0x44)|=1;
 }
 if (!entry.unk0 && entry.unk4) entry.unk4->Release();
}



