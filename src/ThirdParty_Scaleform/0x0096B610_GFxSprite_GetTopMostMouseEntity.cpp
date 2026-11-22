template<class T> struct GPoint { T x,y; };
class GMatrix2D { public: float m[6]; void SetIdentity(); void SetInverse(const GMatrix2D&); GMatrix2D& Prepend(const GMatrix2D&); void Transform(GPoint<float>*, const GPoint<float>&) const; void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; GMatrix2D* FUN_0092AB10(GMatrix2D*); };
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Clear(); };
class GFxSprite;
class Obj { public: bool FUN_009DBE40(GPoint<float>*, unsigned, GFxSprite*); };
void __fastcall FUN_0096B020(char*, void*, void**, const GPoint<float>*, int);
class GFxSprite { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual bool vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual bool vf30(GPoint<float>*, unsigned);
virtual GFxSprite* GetTopMostMouseEntity(GPoint<float>*, unsigned, GFxSprite*);
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual bool vf98();
char pad04[0x20]; GFxSprite* unk24; char pad28[0x20]; GMatrix2D matrix; char pad60[8]; unsigned short unk68; unsigned char unk6A; char pad6B[0x21]; unsigned short unk8C; char pad8E[0x16]; struct Entry { int unk0; GFxSprite* character; } *unkA4; int unkA8; char padAC[0x108]; Obj* unk1B4; char pad1B8[8]; GFxSprite* unk1C0; char pad1C4[4]; unsigned char unk1C8;
GFxSprite* FUN_00966BF0(); GFxSprite* FUN_00965460(); bool FUN_00967F80(); GMatrix2D* FUN_0092AB10(GMatrix2D*); void FUN_0096B020(GArrayDataBase<unsigned char>*, const GPoint<float>*, int);
};
// FUNCTION: 0x0096B610
GFxSprite* GFxSprite::GetTopMostMouseEntity(GPoint<float>* point, volatile unsigned flag, GFxSprite* ignore) {
 if (((unsigned char)(unk8C >> 11) & 1) || (!vf0C() && !unk1C0) || vf98()) return 0;
 if (ignore == this) return 0;
 GMatrix2D local;
 for (int i = 0; i < 6; ++i) local.m[i] = matrix.m[i];
 GPoint<float> pt;
 local.TransformByInverse(&pt, *point);
 GFxSprite* other = FUN_00966BF0();
 if (other) {
  GFxSprite* p = other;
  do { p = p->unk24; if (!p) return 0; } while (p != this);
  return other->GetTopMostMouseEntity(&pt, flag, ignore);
 }
 int count = unkA8;
 GFxSprite* mask = FUN_00965460();
 union { GPoint<float> out; GArrayDataBase<unsigned char> results; };
 if (mask && mask->vf98() && !(mask->unk1C8 & 4)) {
  GMatrix2D trans, temp;
  trans.SetIdentity();
  trans.SetInverse(*mask->FUN_0092AB10(&temp));
  trans.Prepend(*FUN_0092AB10(&temp));
  trans.Transform(&out, pt);
  if (!mask->vf30(&out, 1)) return 0;
 }
 results.data = 0; results.size = 0; results.capacity = 0;
 FUN_0096B020(&results, &pt, 1);
 for (int index = count - 1; index >= 0; --index) {
  GFxSprite* child = unkA4[index].character;
  if (results.size && (!results.data[index] || child->unk68 > 0)) continue;
  if (child->unk6A & 2) continue;
  GFxSprite* found = child->GetTopMostMouseEntity(&pt, flag, ignore);
  if (found && *(unsigned char*)&flag) { results.Clear(); return found; }
  if (!FUN_00967F80() && (!unk1C0 || !unk1C0->FUN_00967F80())) {
   if (found && found != this) {
    GFxSprite* parent = found->unk24;
    if (!parent || !parent->vf0C()) { results.Clear(); return 0; }
    results.Clear(); return found;
   }
  } else if (found) { GFxSprite* result = unk1C0 ? unk1C0 : this; results.Clear(); return result; }
 }
 if (unk1B4 && FUN_00967F80() && unk1B4->FUN_009DBE40(&pt,1,this)) { results.Clear(); return this; }
 results.Clear(); return 0;
}
