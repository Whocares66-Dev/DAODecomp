static struct {
 void FUN_009D42A0(float*,float*);
 // Transforms the four corners and computes their bounding rectangle.
 // FUNCTION: 0x009D4EB0
 __declspec(noinline) void FUN_009D4EB0(float* out, const float* in) {
  float x0=in[0], y0=in[1], x1=in[2], y1=in[1], x2=in[2], y2=in[3], x3=in[0], y3=in[3];
  FUN_009D42A0(&x0,&y0); FUN_009D42A0(&x1,&y1); FUN_009D42A0(&x2,&y2); FUN_009D42A0(&x3,&y3);
  float minx=x0, miny=y0, maxx=x0, maxy=y0;
  if(x1<minx) minx=x1; if(y1<miny) miny=y1; if(maxx<x1) maxx=x1; if(maxy<y1) maxy=y1;
  if(x2<minx) minx=x2; if(y2<miny) miny=y2; if(maxx<x2) maxx=x2; if(maxy<y2) maxy=y2;
  if(x3<minx) minx=x3; if(y3<miny) miny=y3; if(maxx<x3) maxx=x3; if(maxy<y3) maxy=y3;
  out[0]=minx; out[1]=miny; out[2]=maxx; out[3]=maxy;
 }
} object;

void use(float* a, const float* b) { object.FUN_009D4EB0(a,b); }
