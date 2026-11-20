namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned, void* p) { return p; }
class GFxSystemFontResourceKey {
public:
 int unk0; unsigned unk4, unk8; char padC[16];
 GFxSystemFontResourceKey(int, unsigned, int);
};
class GFxResourceData {
public:
 class DataInterface { public: virtual void vf0(); virtual void retain(void*); };
 DataInterface* unk0; GFxSystemFontResourceKey* unk4;
};
class KeyOps { public: virtual void vf0(); virtual void __fastcall release(int); };
extern int DAT_00C193A0;
// Allocates and wraps a system font resource key.
// FUNCTION: 0x0095EBD0
GFxResourceData* FUN_0095EBD0(GFxResourceData* out, int a, unsigned b, int c) {
 GFxSystemFontResourceKey* p = (GFxSystemFontResourceKey*)GMemory::Alloc(28);
 if (p) {
  p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a;
  p = new(p) GFxSystemFontResourceKey(a,b,c);
 } else p = 0;
 ((GFxResourceData::DataInterface*)&DAT_00C193A0)->retain(p);
 out->unk0 = (GFxResourceData::DataInterface*)&DAT_00C193A0; out->unk4 = p;
 if (p) ((void (__fastcall *)(GFxSystemFontResourceKey*, int))(*(void***)((char*)p+8))[1])(p, 0);
 return out;
}


