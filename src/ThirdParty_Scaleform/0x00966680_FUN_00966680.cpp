class GFxSprite {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual int v14(); virtual void v15();
 void FUN_00966680();
 __forceinline void SetFlag(bool x) { if (x) unk6A |= 1; else unk6A &= ~1; }
 char pad04[0x66]; unsigned char unk6A; char pad6B[0x39];
 struct Entry { int unk0; GFxSprite* unk4; } *unkA4;
 int unkA8;
};
// Propagates the flag at offset 0x6a to each child and updates it.
// FUNCTION: 0x00966680
void GFxSprite::FUN_00966680() {
 bool state = v14() != 0;
 if ((unk6A & 1) || !state) {
  for (int i = 0; i < unkA8; ++i) {
   GFxSprite* child = unkA4[i].unk4;
   child->SetFlag((unk6A & 1) || state);
   child->v15();
  }
 }
}
