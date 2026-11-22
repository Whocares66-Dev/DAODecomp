struct Rect { float x1,y1,x2,y2; };
__forceinline unsigned cv(float f) { return (unsigned)f; }
class ObjectView {
public:
 char pad0[0x40]; unsigned unk40; Rect unk44; unsigned unk54; char pad58[0x48]; unsigned char unkA0; char padA1[0x57]; Rect unkF8; char pad108[0x40]; unsigned short unk148; char pad14A[2]; unsigned char unk14C,unk14D,unk14E;
 bool FUN_00991780(); unsigned FUN_00991880(); unsigned FUN_009918A0(); bool FUN_00991C00(unsigned); bool FUN_00991C50(unsigned);
 void FUN_00991E80(const Rect&, int);
};
// Updates the view rectangle and refreshes its layout when needed.
// FUNCTION: 0x00991E80
void ObjectView::FUN_00991E80(const Rect& r, int mode) {
 if (r.x1 != unkF8.x1 || r.x2 != unkF8.x2 || r.y1 != unkF8.y1 || r.y2 != unkF8.y2) {
  unsigned w = cv(unkF8.x2-unkF8.x1);
  unsigned h = cv(unkF8.y2-unkF8.y1);
  float a = r.x1, b = r.y1, c = r.x2, d = r.y2;
  unkF8.x1 = a; unkF8.y1 = b; unkF8.x2 = c; unkF8.y2 = d;
  volatile Rect tmp; tmp.x1 = unkF8.x1; tmp.y1 = unkF8.y1; tmp.x2 = unkF8.x2; tmp.y2 = unkF8.y2;
  tmp.x1 += 40.0; tmp.x2 -= 40.0; tmp.y1 += 40.0; tmp.y2 -= 40.0;
  unk44.x1 = tmp.x1; unk44.y1 = tmp.y1; unk44.x2 = tmp.x2; unk44.y2 = tmp.y2;
  if (mode == 1) {
   unsigned char flags = unk14C;
   if (!(flags & 0x30) && (w == cv(unkF8.x2-unkF8.x1) || (!(unk14D & 8) && !(flags & 3) && !FUN_00991780())) && (h == cv(unkF8.y2-unkF8.y1) || ((flags >> 2 & 3) == 0) || ((flags >> 2 & 3) == 1))) {
    ++unk148;
    unsigned n = FUN_00991880(); if (unk54 > n) FUN_00991C00(n);
    n = FUN_009918A0(); if (unk40 > n) FUN_00991C50(n);
    unkA0 |= 1;
   } else unk14E |= 2;
  }
 }
}


