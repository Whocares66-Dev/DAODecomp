class GMatrix2D {
public:
 float a,b,c,d,e,f;
 void SetInverse(const GMatrix2D&);
 GMatrix2D& Append(const GMatrix2D&);
 GMatrix2D& FUN_00977F00(const float*, const float*);
};
// Constructs transforms from two triangles and combines them.
// FUNCTION: 0x00977F00
GMatrix2D& GMatrix2D::FUN_00977F00(const float* p, const float* q) {
 float x = p[4]-p[0];
 float y = p[3]-p[1];
 float z = p[5]-p[1];
 float u = p[0];
 float v = p[1];
 a = p[2]-p[0]; b=x; c=u; d=y; e=z; f=v;
 GMatrix2D m;
 m.a=q[2]-q[0]; m.b=q[4]-q[0]; m.c=q[0]; m.d=q[3]-q[1]; m.e=q[5]-q[1]; m.f=q[1];
 GMatrix2D n; n.a=a; n.b=x; n.c=u; n.d=y; n.e=z; n.f=v;
 SetInverse(n);
 Append(m);
 return *this;
}

