#include "GFxResource.h"
#include "GFxFont.h"
struct Tag;
struct ResourceResult;
struct ResourceId;
class GFxLoadProcess;

#define GFxFont GfxFontBase
#define GMemory GfxMemory
#define pad60 pad60; GFxFontDataCompactedGfx() throw(); void FUN_00961A10(GFxLoadProcess*, const Tag&)
#define GRefCountBaseImpl GFxFontDataCompactedGfxRefImpl
#define GRefCountBase GFxFontDataCompactedGfxRefBase
#include "GFxFontDataCompactedGfx.h"
#undef GFxFont
#undef GMemory
#undef pad60
#undef GRefCountBaseImpl
#undef GRefCountBase

#define GFxFont SwfFontBase
#define GMemory SwfMemory
#define unk20 unk20; GFxFontDataCompactedSwf() throw(); void FUN_009629C0(GFxLoadProcess*, const Tag&)
#define GRefCountBaseImpl GFxFontDataCompactedSwfRefImpl
#define GRefCountBase GFxFontDataCompactedSwfRefBase
#include "GFxFontDataCompactedSwf.h"
#undef GFxFont
#undef GMemory
#undef unk20
#undef GRefCountBaseImpl
#undef GRefCountBase

#define GFxFont FontDataBase
#define fontData fontData; void FUN_00963DA0(GFxLoadProcess*, const Tag&)
#define GRefCountBaseImpl GFxFontDataRefImpl
#define GRefCountBase GFxFontDataRefBase
#include "GFxFontData.h"
#undef GFxFont
#undef fontData
#undef GRefCountBaseImpl
#undef GRefCountBase

#define unk3C unk3C; bool FUN_00915C40(int)
#include "GFxStream.h"
#undef unk3C

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define GFxLogConstants LoadLogConstants
#define GFxLogBase LoadLogBase
#define unk310 unk310; ResourceResult FUN_0091EBA0(ResourceId, GFxFont*)
#define GRefCountBaseImpl GFxLoadProcessRefImpl
#define GRefCountBase GFxLoadProcessRefBase
#include "GFxLoadProcess.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef GFxLogConstants
#undef GFxLogBase
#undef unk310
#undef GRefCountBaseImpl
#undef GRefCountBase

__forceinline unsigned short ReadU16(GFxStream* stream) {
 reinterpret_cast<unsigned char*>(&stream->unk14)[1] = 0;
 if (int(unsigned(stream->unk2C) - unsigned(stream->unk28)) < 2) stream->FUN_00915C40(2);
 unsigned char*& buffer = reinterpret_cast<unsigned char*&>(stream->unk34);
 unsigned& pos = reinterpret_cast<unsigned&>(stream->unk28);
 unsigned short value = buffer[pos] | (buffer[pos + 1] << 8);
 pos += 2;
 return value;
}

struct Tag { int type; int unk4; int size; };
struct ResourceId { unsigned id; ResourceId(unsigned v) : id(v) {} ResourceId(const ResourceId& r) : id(r.id) {} };
struct ResourceResult { int type; GFxResource* resource; };
struct LoadData { char pad[0x2c]; int flag; };
struct LoadState { char pad[0x10]; LoadData* data; };
struct ChildData { int present; char pad4[0xc]; unsigned flags; };
struct Child { char pad[0x48]; ChildData data; };
__forceinline ChildData* GetData(Child* ch, bool& result) {
 result = false;
 return ch->data.present ? &ch->data : 0;
}

__forceinline int Enabled(GFxLoadProcess* input) { LoadState* state = reinterpret_cast<LoadState*>(input->padLoader); LoadData* data = state->data; return data->flag; }
void FUN_009105E0(char*, int, int);
inline void* operator new(unsigned, void* p) { return p; }
template<class T> __forceinline T* AllocFont(unsigned size) {
 void* p = GMemory::Alloc(size);
 if (p) {
   ((int*)p)[1] = 0x56471e89; ((unsigned*)p)[2] = 0x9fe1234a;
   return new(p) T;
 }
 return 0;
}
// Reads a font definition and registers its resource.
// FUNCTION: 0x00910A50
void __stdcall FUN_00910A50(GFxLoadProcess* input, const Tag& tag) {
 GFxStream* s = reinterpret_cast<GFxStream*>(input->unk310);
 if (!s) s = reinterpret_cast<GFxStream*>(&input->stream);
 unsigned short value = ReadU16(s);
 FUN_009105E0(reinterpret_cast<char*>(input) + 0x1c, (int)"  Font: id = %d\n", value);
 ResourceId id(value);
 Child* ch = reinterpret_cast<Child*>(input->child);
 ChildData* data = &ch->data;
 bool flag = false;
 ChildData* opt = data->present ? data : 0;
 if (opt && (opt->flags & 0x10)) flag = true;
 GFxFont* font;
 if (tag.type == 0x3ed) {
   GFxFontDataCompactedGfx* f = AllocFont<GFxFontDataCompactedGfx>(0x74);
   font = reinterpret_cast<GFxFont*>(f);
   f->FUN_00961A10(input, tag);
 } else if ((tag.type == 0x30 || tag.type == 0x4b) && !flag && Enabled(input)) {
   GFxFontDataCompactedSwf* f = AllocFont<GFxFontDataCompactedSwf>(0x80);
   font = reinterpret_cast<GFxFont*>(f);
   f->FUN_009629C0(input, tag);
 } else {
   GFxFontData* f = AllocFont<GFxFontData>(sizeof(GFxFontData));
   font = reinterpret_cast<GFxFont*>(f);
   f->FUN_00963DA0(input, tag);
 }
 ResourceResult r = input->FUN_0091EBA0(ResourceId(value), font);
 if (!r.type && r.resource) r.resource->Release();
 if (font) reinterpret_cast<RefVtable*>(font->unk8)->release(reinterpret_cast<Ref*>(font), 0);
}
