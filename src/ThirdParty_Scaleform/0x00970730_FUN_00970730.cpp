template<class T> struct GPoint { T x,y; };
struct __declspec(align(8)) GMatrix2D { float m[6]; void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
class GFxButtonCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3(); virtual bool v4(GPoint<float>*, int, GFxButtonCharacter*);
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual GFxButtonCharacter* v17();
 char pad04[0x3c]; GMatrix2D matrix; char pad60[0x38];
 struct Record { GMatrix2D matrix; char pad18[0x20]; int unk38; char pad3c[8]; int unk44; };
 struct Data { char pad0[0x14]; Record* records; unsigned count; };
 Data* data; char pad9c[4]; GFxButtonCharacter** children; unsigned count;
 GFxButtonCharacter* FUN_00970730(GPoint<float>* p, int flags, GFxButtonCharacter* exclude);
};
// Tests visible button records after transforming the point into their local coordinates.
// FUNCTION: 0x00970730
GFxButtonCharacter* GFxButtonCharacter::FUN_00970730(GPoint<float>* p, int flags, GFxButtonCharacter* exclude) {
 if (v3() && exclude != this) {
  GMatrix2D m;
  for (int j=0; j<6; ++j) m.m[j] = matrix.m[j];
  GPoint<float> local, hit;
  m.TransformByInverse(&local, *p);
  for (unsigned i=0; i<data->count; ++i) {
   Record* r = &data->records[i];
   if (r->unk38 != 0x40000 && (r->unk44 & 1)) {
    r->matrix.TransformByInverse(&hit, local);
    if (i < count) { GFxButtonCharacter* child = children[i]; if (child && child->v17()->v4(&hit, 1, this)) return this; }
   }
  }
 }
 return 0;
}

