#include <stddef.h>
#include <string.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct RefData;
void __fastcall FUN_0090FC30(RefData**);
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
class RCPtr {
public:
 void FUN_0090F970(const char*);
 void FUN_0090F6E0(const char*);
};
struct GInput {
 virtual void vf0();
 virtual void vf1();
 virtual int vf2();
};
// Sprite layout agrees with GFxSprite::OnButtonEvent (parent +0x24, level +0x1A8).
class GFxSprite {
public:
 virtual void vf0();
 virtual void vf1();
 virtual const char*** vf2();
 char pad04[0x20];
 GFxSprite* unk24;
 char pad28[0x44];
 GInput unk6C;
 char pad70[0x138];
 int unk1A8;
 void FUN_0097B3D0(RCPtr*);
};
// Builds a character path or a level name in the supplied string.
// FUNCTION: 0x0097B3D0
void GFxSprite::FUN_0097B3D0(RCPtr* out) {
 if (unk24) {
  unk24->FUN_0097B3D0(out);
  out->FUN_0090F970(".");
  out->FUN_0090F970(**vf2());
 } else if (unk6C.vf2() == 2) {
  char buf[64] = {0};
  FUN_0090B0D0(buf, 64, "_level%d", unk1A8);
  out->FUN_0090F6E0(buf);
 } else {
  FUN_0090FC30((RefData**)out);
 }
}

