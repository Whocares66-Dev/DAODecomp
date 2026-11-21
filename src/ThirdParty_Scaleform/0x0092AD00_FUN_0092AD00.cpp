template<class T> struct GPoint { T x,y; };
struct GMatrix2D { float a,b,c,d,e,f; GMatrix2D(const GMatrix2D& m): a(m.a),b(m.b),c(m.c),d(m.d),e(m.e),f(m.f) {} void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
struct Root { unsigned char FUN_0092ABE0(); };
struct ScaleformThing { bool FUN_00967F80(); };
struct Kind { virtual void v0(); virtual void v1(); virtual int GetKind(); };
struct Data { char pad[0x28]; unsigned char flags; };
struct Text { char pad[0x10]; Data* data; bool FUN_009969D0(float,float,int*); };
struct GFxEditTextCharacter {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual bool v12(GPoint<float>*, int);
 char pad4[0x20]; GFxEditTextCharacter* parent; char pad28[0x20]; GMatrix2D matrix; char pad60[8]; short unk68; char pad6a[2]; Kind kind; char pad70[0x1c]; unsigned short flags8c; char pad8e[0xe]; Text* text; char pada0[0x24]; unsigned short low : 1; unsigned short bit : 1; unsigned short high : 6;
 __forceinline bool GetFlags() const { return bit; }
 GFxEditTextCharacter* FUN_0092AD00(GPoint<float>*, bool, GFxEditTextCharacter*);
};
// Finds an eligible character at a transformed point.
// FUNCTION: 0x0092AD00
GFxEditTextCharacter* GFxEditTextCharacter::FUN_0092AD00(GPoint<float>* p, bool flag, GFxEditTextCharacter* stop) {
 unsigned short bits = flags8c; bits >>= 11; if (((unsigned char)bits & 1) || !v3()) return 0;
 if (stop != this) {
  GMatrix2D m = matrix; GPoint<float> pt;
  m.TransformByInverse(&pt,*p);
  if (!unk68 && v12(&pt,1)) {
   if (flag || ((Root*)this)->FUN_0092ABE0() || (!((Root*)this)->FUN_0092ABE0() && GetFlags() && (text->data->flags & 1) && text->FUN_009969D0(pt.x,pt.y,0))) return this;
   GFxEditTextCharacter* cur = parent;
   while (cur && cur->kind.GetKind() == 2) {
    if (((ScaleformThing*)cur)->FUN_00967F80() && (!stop || cur != stop)) return cur;
    cur = cur->parent;
   }
  }
 }
 return 0;
}



