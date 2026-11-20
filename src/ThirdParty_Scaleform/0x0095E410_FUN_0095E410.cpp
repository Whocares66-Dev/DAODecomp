class GFxFontData {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual float v8(unsigned);
 int pad[13];
 struct Glyph { int unk0, unk4; unsigned short unk8, unkA; } *unk38;
 unsigned unk3C;
 float FUN_0095E410(unsigned index);
};
// Returns a glyph metric, falling back to a virtual method when unavailable.
// FUNCTION: 0x0095E410
float GFxFontData::FUN_0095E410(unsigned index) {
 if (index == 0xffffffff) return 512.0f;
 if (index < unk3C) {
  float value = unk38[index].unk8 / 20.0;
  if (value != 0.0f) return value;
 }
 return v8(index);
}
