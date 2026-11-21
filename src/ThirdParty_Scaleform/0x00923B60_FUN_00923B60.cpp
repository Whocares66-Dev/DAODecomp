struct Rect { float x,y,z,w; };
class FUN_009992E0_owner { public: char FUN_009992E0(unsigned, float*, int*, int*, char); };
__forceinline char CallRect(FUN_009992E0_owner* p, unsigned i, float* r) { return p->FUN_009992E0(i,r,0,0,0); }
class GFxUnknown { public: char pad[0x11c]; FUN_009992E0_owner* unk11C; int FUN_00996600(); };
unsigned int __fastcall FUN_009965E0(unsigned char*);
class GFxEditTextCharacter { public: char pad[0x9c]; GFxUnknown* unk9C; Rect* FUN_00923B60(Rect*, unsigned, float*, float*); };
// Retrieves a rectangle and optional dimensions for an index.
// FUNCTION: 0x00923B60
Rect* GFxEditTextCharacter::FUN_00923B60(Rect* out, unsigned index, float* width, float* height) {
 Rect r;
 GFxUnknown* p = unk9C;
 if (p->unk11C && CallRect((FUN_009992E0_owner* volatile&)p->unk11C, index, &r.x)) {
  if (width) *width = (float)FUN_009965E0((unsigned char*)unk9C);
  if (height) *height = (float)(unsigned)unk9C->FUN_00996600();
  out->x = r.x; out->y = r.y; out->z = r.z; out->w = r.w;
  return out;
 }
 if (width) *width = 0.0f;
 if (height) *height = 0.0f;
 return out;
}






