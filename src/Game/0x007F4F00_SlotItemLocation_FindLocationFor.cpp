struct SlotItemLocationOut {
  int unk0;
  int unk4;
  unsigned unk8;
  unsigned unkC;
  unsigned unk10;
  unsigned unk14;
};

class SlotItemLocation {
public:
  SlotItemLocationOut *FindLocationFor(SlotItemLocationOut *out, int arg2);
};

// FUNCTION: 0x007F4F00
SlotItemLocationOut *SlotItemLocation::FindLocationFor(SlotItemLocationOut *out,
                                                       int arg2) {
  unsigned *p = (unsigned *)out;
  for (int i = 0; i < 6; ++i)
    p[i] = 255;
  for (int j = 0; j < 2; ++j)
    p[j] = ~0u;
  p[0] = 0;
  p[1] = 0;
  p[2] = 255;
  p[3] = ~0u;
  p[4] = ~0u;
  p[5] = ~0u;
  return out;
}
