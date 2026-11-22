struct Curve { char pad[12]; float x,y; float* points; unsigned count; char pad2[8]; };
class GFxMorphCharacterDef { public: char pad[0xd0]; Curve* curves; unsigned count; void FUN_0095C640(float*); };
__forceinline float minimum(float a,float b) { return a<b?a:b; }
__forceinline float maximum(float a,float b) { return a>b?a:b; }
__forceinline void bounds(float* b,float x,float y) { b[0]=minimum(b[0],x); b[1]=minimum(b[1],y); b[2]=maximum(b[2],x); b[3]=maximum(b[3],y); }
__forceinline float extremum(float a,float b,float c) { float d=b*2.0-a-c; return d==0.0?-1.0:(b-a)/d; }
__forceinline float lerp(float a,float b,float t) { return (b-a)*t+a; }
__forceinline void evaluate(float* out,float x,float y,float cx,float cy,float* p,float t) {
 float a=lerp(x,cx,t), b=lerp(y,cy,t);
 float ex=lerp(a,lerp(cx,p[2],t),t), ey=lerp(b,lerp(cy,p[3],t),t);
 bounds(out,ex,ey);
}
// Computes the bounds of quadratic curves.
// FUNCTION: 0x0095C640
void GFxMorphCharacterDef::FUN_0095C640(float* b) {
 b[0]=10000000000.0f; b[1]=10000000000.0f; b[2]=-10000000000.0f; b[3]=-10000000000.0f;
 for(unsigned i=0,n=count;i<n;i++) { Curve& c=curves[i]; float x=c.x,y=c.y; bounds(b,x,y);
 for(unsigned j=0,n=c.count;j<n;j++) { float* p=c.points+j*4; float t=extremum(x,p[0],p[2]);
 if(t>0.0 && t<1.0) { evaluate(b,x,y,p[0],p[1],p,t); }
 t=extremum(y,p[1],p[3]);
 if(t>0.0 && t<1.0) { evaluate(b,x,y,p[0],p[1],p,t); }
 bounds(b,p[2],p[3]); x=p[2]; y=p[3]; }
 }
}
