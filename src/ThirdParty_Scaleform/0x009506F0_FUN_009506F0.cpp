float FUN_00920110(float);
class FUN_0094DBF0_owner { public: void SetValue(unsigned, const float*); };
class ScaleformObject { public: void FUN_0094DC30(unsigned, float*, unsigned short, unsigned char); };
class GFxMovieRoot {
public:
 char pad0[0x70]; float unk70, unk74, unk78, unk7C;
 char pad80[0x78]; FUN_0094DBF0_owner unkF8;
 char padF9[0x817]; unsigned unk910[42]; unsigned unk9B8;
 void FUN_009506F0(float, float, unsigned, unsigned);
};
// Transforms coordinates and updates button state for an input index.
// FUNCTION: 0x009506F0
void GFxMovieRoot::FUN_009506F0(float x, float y, unsigned buttons, unsigned index) {
 float pos[2];
 pos[0] = FUN_00920110(unk70*x + unk78);
 pos[1] = FUN_00920110(unk74*y + unk7C);
 if (index < unk9B8) {
  unkF8.SetValue(index, pos);
  unsigned old = unk910[index*12];
  unsigned bit = 1;
  int count = 16;
  do {
   unsigned cur = bit & buttons;
   if (!cur || (old & bit)) {
    unsigned prev = bit & old;
    if (prev && !cur) ((ScaleformObject*)&unkF8)->FUN_0094DC30(index, pos, (unsigned short)prev, 0x80);
   } else ((ScaleformObject*)&unkF8)->FUN_0094DC30(index, pos, (unsigned short)cur, 0);
   bit *= 2;
  } while (--count);
 }
}

