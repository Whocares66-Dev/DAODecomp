namespace Animation {
class ModelAnimationTree {
public:
 class Entry {
 public:
  void Advance(double dt, unsigned int flags);
  int pad0[8];
  float rate;
  int unk24;
  int unk28;
  unsigned short clipId;
  unsigned short playhead;
 };
};
}
using namespace Animation;
// FUNCTION: 0x00811BE0
void ModelAnimationTree::Entry::Advance(double dt, unsigned int flags)
{
 if (rate != 0.0f) {
  int step = (int)((double)rate * dt);
  int v = (int)(unsigned short)step + (int)playhead;
  unsigned char nf = (unsigned char)~flags;
  if (nf & 1) {
   v = (v + 0x10000) % 0x10000;
  } else {
   v &= (v <= 0) - 1;
   if (v >= 0xffff) v = 0xffff;
  }
  playhead = (unsigned short)v;
 }
}
