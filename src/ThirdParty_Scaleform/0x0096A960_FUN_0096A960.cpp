struct GMatrix2D { float M[6]; GMatrix2D& operator=(const GMatrix2D& o) { M[0]=o.M[0]; M[1]=o.M[1]; M[2]=o.M[2]; M[3]=o.M[3]; M[4]=o.M[4]; M[5]=o.M[5]; return *this; } void SetIdentity(); GMatrix2D& Prepend(const GMatrix2D&); };
struct GRect { float x1,y1,x2,y2; GRect& operator=(const GRect& o) { x1=o.x1; y1=o.y1; x2=o.x2; y2=o.y2; return *this; } };
struct GFxSprite;
struct Entry { int unk0; GFxSprite* object; };
struct GFxSprite {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10();
 virtual GRect* vfunction12(GRect*, const GMatrix2D& m); GRect FUN_0096A960(const GMatrix2D& m);
 char pad4[0x44]; GMatrix2D matrix; char pad60[0x44]; Entry* entries; unsigned count;
};
// Computes the union of transformed child bounds.
// FUNCTION: 0x0096A960
GRect GFxSprite::FUN_0096A960(const GMatrix2D& m) {
 GRect result = {0,0,0,0};
 struct { unsigned n; float x1; } state; state.n = count;
 GMatrix2D mat; mat.SetIdentity();
 for (unsigned i=0;i<state.n;++i) {
  GFxSprite* child=entries[i].object;
  if (child) {
   mat=m; mat.Prepend(child->matrix);
   GRect tmp; GRect* p = child->vfunction12(&tmp, mat); GRect r; r.x1=p->x1; r.y1=p->y1; r.x2=p->x2; r.y2=p->y2;
   if (!(r.x1 >= r.x2) && !(r.y1 >= r.y2)) {
    if (!(result.x1 >= result.x2) && !(result.y1 >= result.y2)) {

     struct { float y1, x2, y2; } tail; state.x1 = result.x1 > r.x1 ? r.x1 : result.x1;
     tail.x2 = r.x2 < result.x2 ? result.x2 : r.x2;
     tail.y1 = result.y1 > r.y1 ? r.y1 : result.y1;
     tail.y2 = r.y2 < result.y2 ? result.y2 : r.y2;
     result.x1=state.x1; result.y1=tail.y1; result.x2=tail.x2; result.y2=tail.y2;
    } else result=r;
   }
  }
 }
 return result;
}









