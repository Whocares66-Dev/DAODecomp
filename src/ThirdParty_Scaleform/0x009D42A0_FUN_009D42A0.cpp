extern unsigned char DAT_00B55070[];
struct Matrix { float a,b,c,d,e,f; };
__forceinline void apply(Matrix* m, float* x, float* y) { float a=*x, b=*y; *x=b*m->b+a*m->a+m->c; *y=b*m->e+m->d*a+m->f; }
static struct {
 char pad[0x38]; Matrix first; char pad50[0x18]; float x0,y0,x1,y1; Matrix last;
 // Transforms a point through three affine matrices, selecting the middle matrix by region.
 // FUNCTION: 0x009D42A0
 __declspec(noinline) void FUN_009D42A0(float* x, float* y) {
  apply(&first,x,y);
  int c1=*x>x1; int c2=y1<*y; int c3=*x<x0; int c4=*y<y0; unsigned i=(((c4*2 | c3)*2 | c2)*2 | c1);
  Matrix* m=(Matrix*)((char*)this+(DAT_00B55070[i]+6)*24);
  apply(m,x,y);
  apply(&last,x,y);
 }
} object;
void use(float* x, float* y) { object.FUN_009D42A0(x,y); }
