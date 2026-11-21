template<class T> struct GPoint { T x,y; };
template<class T> struct GRect { T x1,y1,x2,y2; };
class GMatrix2D { public: float M00, unk4, unk8, M10, unk10, unk14; void Transform(GPoint<float>*, const GPoint<float>&) const; void EncloseTransform(GRect<float>*, const GRect<float>&) const; };
__declspec(noinline) void GMatrix2D::Transform(GPoint<float>* out, const GPoint<float>& v) const { out->x = v.x * M00 + unk4 * v.y + unk8; out->y = M10 * v.x + unk10 * v.y + unk14; }
template<class T> __forceinline T minval(T a, T b) { return a < b ? a : b; }
template<class T> __forceinline T maxval(T a, T b) { return a < b ? b : a; }
// FUNCTION: 0x00978020
void GMatrix2D::EncloseTransform(GRect<float>* out, const GRect<float>& r) const {
 GPoint<float> p, a,b,c,d;
 p.x=r.x1; p.y=r.y1; Transform(&a,p);
 p.x=r.x2; p.y=r.y1; Transform(&b,p);
 p.x=r.x2; p.y=r.y2; Transform(&c,p);
 p.x=r.x1; p.y=r.y2; Transform(&d,p);
 out->x1=a.x; out->y1=a.y; out->x2=a.x; out->y2=a.y;
 out->x1 = minval(out->x1, b.x);
 out->y1 = minval(out->y1, b.y);
 out->x2 = maxval(b.x, out->x2);
 out->y2 = maxval(b.y, out->y2);
 out->x1 = minval(out->x1, c.x);
 out->y1 = minval(out->y1, c.y);
 out->x2 = maxval(c.x, out->x2);
 out->y2 = maxval(c.y, out->y2);
 out->x1 = minval(out->x1, d.x);
 out->y1 = minval(out->y1, d.y);
 out->x2 = maxval(d.x, out->x2);
 out->y2 = maxval(d.y, out->y2);
}




