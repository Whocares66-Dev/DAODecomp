struct Rect { float x1,y1,x2,y2; };
struct Glyph { float width; short x,y; unsigned short w,h; };
struct Shape { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void GetBounds(Rect*); };
class GFxFontData {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
 virtual double f10(unsigned); virtual double f11(unsigned);
 char pad[0x24]; Shape** shapes; unsigned shapeCount; char pad30[8]; Glyph* glyphs; unsigned glyphCount;
 Rect* FUN_0095E4C0(unsigned index, Rect* out);
};
// Computes the bounds of a glyph or its associated shape.
// FUNCTION: 0x0095E4C0
Rect* GFxFontData::FUN_0095E4C0(unsigned index, Rect* out) {
 if(index == (unsigned)-1) {
  out->x1=out->y1=0.0f;
  float v=f10(-1);
  out->x2=out->x1+v;
  v=f11(-1);
  out->y2=out->y1+v;
  return out;
 }
 if(index < glyphCount) {
  Glyph* g=&glyphs[index];
  float w=(float)g->w/20.0;
  if(w==0.0f) w=g->width;
  float h=(float)g->h/20.0;
  out->x1=(float)g->x/20.0;
  out->y1=(float)g->y/20.0;
  out->x2=out->x1+w;
  out->y2=out->y1+h;
  return out;
 }
 out->x1=out->y1=0.0f;
 out->y2=out->x2=out->x1+out->y1;
 Shape* shape;
 if(index < shapeCount && (shape=shapes[index]) != 0) {
  Rect r;
  shape->GetBounds(&r);
  if(r.x2 >= r.x1 && r.y2 >= r.y1) {
   out->x1=r.x1; out->y1=r.y1;
   float w=(double)r.x2-r.x1; out->x2=out->x1+w; w=(double)r.y2-r.y1; out->y2=out->y1+w;
  }
 }
 return out;
}


