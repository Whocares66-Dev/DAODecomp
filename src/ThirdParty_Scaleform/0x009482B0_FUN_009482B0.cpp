class GFxShapeNoStyles { public: void FUN_009482B0(float* bounds); };
struct Result { float x, y, endX, endY; bool curved; };
struct Stream { unsigned char* p; unsigned pos, end; int x, y, flags; unsigned mask; short* s; int* i; float scale; void FUN_00945AF0(Result*, bool); void FUN_00946AB0(struct ScaleformObject*); };
struct ScaleformObject { GFxShapeNoStyles* source; unsigned char* p; unsigned a,b,c,d,pos,end; float scale; ScaleformObject(GFxShapeNoStyles*); void FUN_00945E70(); void FUN_00946CB0(Stream*); };
__forceinline float Min(float a, float b) { return a < b ? a : b; }
__forceinline float Max(float a, float b) { return b < a ? a : b; }
__forceinline float Lerp(float a, float b, float t) { return a + t*(b-a); }
__forceinline float Root(float a, float b, float c) { float d=(2.0f*b)-a-c; return d==0.0f?-1.0f:(b-a)/d; }
// Computes the bounds of a shape's straight and curved edges.
// FUNCTION: 0x009482B0
void GFxShapeNoStyles::FUN_009482B0(float* bounds) {
 bounds[0]=10000000000.0f; bounds[1]=10000000000.0f; bounds[2]=-10000000000.0f; bounds[3]=-10000000000.0f;
 ScaleformObject input(this);
 while(input.pos<input.end) {
  if ((*input.p & 7)==0) {
   if(input.pos>=input.end) return;
   ++input.p; ++input.pos; input.FUN_00945E70();
  } else {
   Stream stream; stream.FUN_00946AB0(&input);
   float y; float x=stream.scale*stream.x; y=stream.scale*stream.y;
   bounds[0]=Min(bounds[0],x); bounds[1]=Min(bounds[1],y);
   bounds[2]=Max(bounds[2],x); bounds[3]=Max(bounds[3],y);
   while(stream.pos<stream.end) {
    Result r; stream.FUN_00945AF0(&r,false);
    if(r.curved) {
     float t=Root(x,r.x,r.endX);
     if(t>0.0f && t<1.0f) {
      float a=(r.x-x)*t+x, b=y+t*(r.y-y);
      float xx=Lerp(a,Lerp(r.x,r.endX,t),t), yy=Lerp(b,Lerp(r.y,r.endY,t),t);
      bounds[0]=Min(bounds[0],xx); bounds[1]=Min(bounds[1],yy);
      bounds[2]=Max(bounds[2],xx); bounds[3]=Max(bounds[3],yy);
     }
     t=Root(y,r.y,r.endY);
     if(t>0.0f && t<1.0f) {
      float a=(r.x-x)*t+x, b=(r.y-y)*t+y;
      float xx=Lerp(a,Lerp(r.x,r.endX,t),t), yy=Lerp(b,Lerp(r.y,r.endY,t),t);
      bounds[0]=Min(bounds[0],xx); bounds[1]=Min(bounds[1],yy);
      bounds[2]=Max(bounds[2],xx); bounds[3]=Max(bounds[3],yy);
     }
    }
    bounds[0]=Min(bounds[0],r.endX); bounds[1]=Min(bounds[1],r.endY);
    bounds[2]=Max(bounds[2],r.endX); bounds[3]=Max(bounds[3],r.endY);
    x=r.endX; y=r.endY;
   }
   input.FUN_00946CB0(&stream);
  }
 }
}


