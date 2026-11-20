#include <intrin.h>
struct Event { int type; int unk4; short unk8; char unkA, unkB, unkC, unkD; };
struct GFxSprite {
 virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
 virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
 virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
 virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
 virtual char* vfunction17();
 virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
 virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
 virtual void v19(); virtual void v1A(); virtual void v1B(); virtual void v1C();
 virtual void v1D(); virtual void v1E(); virtual void v1F(); virtual void v20();
 virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
 virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
 virtual void v29(); virtual void v2A(); virtual void v2B(); virtual void v2C();
 virtual void v2D(); virtual void v2E(); virtual void v2F(); virtual void v30();
 virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
 virtual void v35(); virtual void v36(); virtual void OnButtonEvent(Event*);
 bool FUN_00967F80();
 void FUN_009681B0();
};
// Sends a button event when the sprite is eligible and its state permits it.
// FUNCTION: 0x009681B0
void GFxSprite::FUN_009681B0() {
 if (FUN_00967F80()) {
  char* p = vfunction17() + 0xae6;
  _ReadWriteBarrier();
  if (*p != 1) {
   Event e;
   e.unk4 = 0; e.unk8 = 0; e.unkA = 0; e.unkC = 0; e.unkD = 0;
   e.type = 0x2000; e.unkB = -1;
   OnButtonEvent(&e);
  }
 }
}

