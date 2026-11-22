#include <string.h>
namespace GMemory { void __stdcall Free(void*); void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); }
struct Font;
struct FontOps { void* pad[13]; int (__thiscall *count)(Font*); };
struct Font { FontOps* ops; __forceinline int Count() { return ops->count(this); } };
struct GFxTextureGlyphData;
struct FontHolder { int pad[3]; Font* font; GFxTextureGlyphData* data; };
struct Input { FontHolder** data; unsigned size; };
struct GFxArrayData { void* data; unsigned size; unsigned capacity; __declspec(noalias) void FUN_00979560(unsigned);
 __forceinline void Reserve(unsigned n) { unsigned flags=capacity>>30; if(flags) { if((unsigned char)(flags>>1)&1) { if(n < (capacity & 0x3fffffff)) return; } if((flags&1) && !n) return; } capacity=(capacity&0xc0000000)|n; if(!n) { if(data) GMemory::Free(data); data=0; } else if(data) data=GMemory::Realloc(data,n*40); else { data=GMemory::Alloc(n*40); memset(data,0,n*40); } }
}; typedef GFxArrayData GlyphArray;
struct PackingConfig { int pad[10]; int limit; };
struct Entry { int value; int pad[4]; };
struct Table { int pad; unsigned size; Entry entries[1]; };
struct Buffer356 { PackingConfig* config; int pad[0x158/4]; Table* table; __declspec(noalias) void FUN_0097A8E0(GlyphArray*, FontHolder*); __declspec(noalias) int FUN_0097A630(GlyphArray*); __declspec(noalias) void FUN_00979930(GlyphArray*, int); void FUN_0097AB80(Input*); };
// Builds and packs glyph records for fonts without existing texture data.
// FUNCTION: 0x0097AB80
void Buffer356::FUN_0097AB80(Input* input) {
 unsigned i=0; unsigned total=0;
 for (; i < input->size; ++i) {
  FontHolder* item = input->data[i];
  if (!item->data && (!config->limit || item->font->Count() <= config->limit))
   total += input->data[i]->font->Count();
 }
 GlyphArray glyphs = {0,0,0}; glyphs.FUN_00979560(total);
 if (table) {
  unsigned n = table->size;
  for (unsigned j=0; j<=n; ++j) { if (table->entries[j].value != -2) table->entries[j].value = -2; }
  GMemory::Free(table); table = 0;
 }
 for (i=0; i<input->size; ++i) {
  FontHolder* item = input->data[i];
  if (!item->data && (!config->limit || item->font->Count() <= config->limit)) FUN_0097A8E0(&glyphs,input->data[i]);
 }
 int n = FUN_0097A630(&glyphs); FUN_00979930(&glyphs,n);
 GlyphArray cleanup = glyphs;
 cleanup.Reserve(0);
 if (cleanup.data) GMemory::Free(cleanup.data);
}
