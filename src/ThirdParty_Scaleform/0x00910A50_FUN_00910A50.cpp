#include "GFxResource.h"

class GMemory { public: static void* __stdcall Alloc(unsigned); };
class GFxStream {
public:
 char pad[0x15]; unsigned char bit; char pad16[0x12];
 unsigned pos, size; int unk30; unsigned char* buffer;
 bool FUN_00915C40(int);
 __forceinline unsigned short ReadU16() {
  bit = 0;
  if ((int)(size - pos) < 2) FUN_00915C40(2);
  unsigned short value = buffer[pos] | (buffer[pos+1] << 8);
  pos += 2;
  return value;
 }
};
struct Tag { int type; int unk4; int size; };
class GFxFont;
struct RefVtable { void* unk0; void (__fastcall *release)(GFxFont*, int); };
class GFxFont {
public:
 int unk0, unk4; RefVtable* iface;
};
class GFxFontData : public GFxFont {
public:
 char padC[0x3c];
 GFxFontData() throw();
 void FUN_00963DA0(class GFxLoadProcess*, const Tag&);
};
class GFxFontDataCompactedGfx : public GFxFont {
public:
 char padC[0x68];
 GFxFontDataCompactedGfx() throw();
 void FUN_00961A10(class GFxLoadProcess*, const Tag&);
};
class GFxFontDataCompactedSwf : public GFxFont {
public:
 char padC[0x74];
 GFxFontDataCompactedSwf() throw();
 void FUN_009629C0(class GFxLoadProcess*, const Tag&);
};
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

class GFxLoadProcess {
public:
 char pad[0x18]; LoadState* state; char log[0xc]; Child* child; int unk2c; GFxStream stream; char pad68[0x310-0x68]; GFxStream* alternateStream;
 ResourceResult FUN_0091EBA0(ResourceId, GFxFont*);
};
__forceinline int Enabled(GFxLoadProcess* input) { LoadState* state = input->state; LoadData* data = state->data; return data->flag; }
void FUN_009105E0(char*, int, int);
inline void* operator new(unsigned, void* p) { return p; }
template<class T> __forceinline T* AllocFont() {
 void* p = GMemory::Alloc(sizeof(T));
 if (p) {
   ((int*)p)[1] = 0x56471e89; ((unsigned*)p)[2] = 0x9fe1234a;
   return new(p) T;
 }
 return 0;
}
// Reads a font definition and registers its resource.
// FUNCTION: 0x00910A50
void __stdcall FUN_00910A50(GFxLoadProcess* input, const Tag& tag) {
 GFxStream* s = input->alternateStream;
 if (!s) s = &input->stream;
 unsigned short value = s->ReadU16();
 FUN_009105E0(input->log, (int)"  Font: id = %d\n", value);
 ResourceId id(value);
 Child* ch = input->child;
 ChildData* data = &ch->data;
 bool flag = false;
 ChildData* opt = data->present ? data : 0;
 if (opt && (opt->flags & 0x10)) flag = true;
 GFxFont* font;
 if (tag.type == 0x3ed) {
   GFxFontDataCompactedGfx* f = AllocFont<GFxFontDataCompactedGfx>();
   font = f;
   f->FUN_00961A10(input, tag);
 } else if ((tag.type == 0x30 || tag.type == 0x4b) && !flag && Enabled(input)) {
   GFxFontDataCompactedSwf* f = AllocFont<GFxFontDataCompactedSwf>();
   font = f;
   f->FUN_009629C0(input, tag);
 } else {
   GFxFontData* f = AllocFont<GFxFontData>();
   font = f;
   f->FUN_00963DA0(input, tag);
 }
 ResourceResult r = input->FUN_0091EBA0(ResourceId(value), font);
 if (!r.type && r.resource) r.resource->Release();
 if (font) font->iface->release(font, 0);
}
