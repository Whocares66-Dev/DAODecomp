template<class T> struct GRect {
 T x1,y1,x2,y2;
 __forceinline GRect() {}
 __forceinline GRect(const GRect& r) { y1=r.y1; x2=r.x2; y2=r.y2; x1=r.x1; }
 __forceinline GRect& operator=(const GRect& r) { T top=r.y1, right=r.x2, bottom=r.y2; x1=r.x1; y1=top; x2=right; y2=bottom; return *this; }
 __forceinline bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
};
struct GMatrix2D { float a,b,c,d,e,f; __forceinline GMatrix2D& operator=(const GMatrix2D& m) { a=m.a; b=m.b; c=m.c; d=m.d; e=m.e; f=m.f; return *this; } void SetIdentity(); GMatrix2D& Prepend(const GMatrix2D&); void EncloseTransform(GRect<float>*, const GRect<float>&) const; };
struct Object { void FUN_009DBD10(GRect<float>*); };
struct GFxCharacter {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual bool v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual GRect<float>* v10(GRect<float>*, const GMatrix2D&);
 char pad[0x44]; GMatrix2D matrix;
};
struct Entry { int unk0; GFxCharacter* character; };
struct GFxSprite { char pad[0xa4]; Entry* entries; unsigned count; char padAC[0x108]; Object* object; GRect<float> FUN_0096A660(const GMatrix2D&); };
// Computes the union of transformed bounds of visible children and the attached object.
// FUNCTION: 0x0096A660
GRect<float> GFxSprite::FUN_0096A660(const GMatrix2D& matrix) {
 GRect<float> out; out.x1=0.0f; out.y1=0.0f; unsigned n=count; out.x2=0.0f; out.y2=0.0f;
 GRect<float> r, temp;
 GMatrix2D m; m.SetIdentity();
 for (unsigned i=0; i<n; ++i) {
  GFxCharacter* child=entries[i].character;
  if (child && child->v3()) {
   m=matrix; m.Prepend(child->matrix);
   r=*child->v10(&temp,m);
   if (!r.IsEmpty()) {
    if (!out.IsEmpty()) {
     GRect<float> u;
     u.x1=out.x1 > r.x1 ? r.x1 : out.x1;
     u.x2=r.x2 < out.x2 ? out.x2 : r.x2;
     u.y1=out.y1 > r.y1 ? r.y1 : out.y1;
     u.y2=r.y2 < out.y2 ? out.y2 : r.y2;
     out=u;
    } else out=r;
   }
  }
 }
 if (object) {
  object->FUN_009DBD10(&r);
  if (!r.IsEmpty()) {
   matrix.EncloseTransform(&temp,r);
   if (!out.IsEmpty()) {
    GRect<float> u;
    u.x1=out.x1 > temp.x1 ? temp.x1 : out.x1;
    u.x2=out.x2 > temp.x2 ? out.x2 : temp.x2;
    u.y1=out.y1 > temp.y1 ? temp.y1 : out.y1;
    u.y2=out.y2 > temp.y2 ? out.y2 : temp.y2;
    out=u;
   } else out=temp;
  }
 }
 return out;
}
