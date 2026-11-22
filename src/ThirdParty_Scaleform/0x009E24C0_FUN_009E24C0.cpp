struct Point { float x,y; };
struct Points { int pad0[5]; Point** pages; };
struct Path { Points* points; unsigned count, start; int left,right; int unk14; };
struct Paths { int pad0[7]; unsigned count; int pad20[2]; Path** pages; };
__forceinline Point& At(Path* p,unsigned j) { unsigned n=p->start+j; return p->points->pages[n>>8][n&255]; }
class ScaleformObject { public: void FUN_009E16B0(float,float); void FUN_009E2440(float,float); void FUN_009E24C0(Paths*,float,float,float,float,int); };
// Draws paths matching a style in forward and reverse order.
// FUNCTION: 0x009E24C0
void ScaleformObject::FUN_009E24C0(Paths* paths,float sx,float sy,float tx,float ty,int style) {
 for (unsigned i=0; i<paths->count; ++i) {
  Path* p=&paths->pages[i>>6][i&63];
  if (p->left != p->right) {
   if (style >= 0) { if(p->left == style) goto forward; goto checkRight; }
   if(p->left < 0) goto checkStyle;
   forward: {
    FUN_009E16B0(At(p,0).x*sx+tx,At(p,0).y*sy+ty);
    for(unsigned j=1;j<p->count;++j) { FUN_009E2440(At(p,j).x*sx+tx,At(p,j).y*sy+ty); }
   }
   checkStyle: if (style < 0) goto rightNegative;
   checkRight: if (p->right == style) goto reverse;
   if (style >= 0) goto nextPath;
   rightNegative: if (p->right < 0) goto nextPath;
   reverse: {
    FUN_009E16B0(At(p,p->count-1).x*sx+tx,At(p,p->count-1).y*sy+ty);
    for(unsigned j=p->count;j>1;--j) { FUN_009E2440(At(p,j-2).x*sx+tx,At(p,j-2).y*sy+ty); }
   }
  }
  nextPath:;
 }
}
