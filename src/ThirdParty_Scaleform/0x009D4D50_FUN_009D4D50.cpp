struct FUN_00977FE0_Context { void FUN_00977FE0(float, float, float, float, float*); };
struct Rect { float x1,y1,x2,y2; FUN_00977FE0_Context context; char pad[20]; };
struct FUN_009D4D50_Context {
 char pad[0x168]; Rect* rects; unsigned count;
 void FUN_009D42A0(float*, float*);
 void FUN_009D4D50();
};
// Transforms three rectangle corners and updates each nonempty rectangle.
// FUNCTION: 0x009D4D50
void FUN_009D4D50_Context::FUN_009D4D50() {
 for (unsigned i=0; i<count; ++i) {
  Rect* r = &rects[i];
  if (r->x1 < r->x2 && r->y1 < r->y2) {
   struct Points { float x1,y1,x2,y2,x3,y3; } points;
   points.x1=r->x1; points.y1=r->y1; points.x2=r->x2; points.y2=r->y1; points.x3=r->x2; points.y3=r->y2;
   FUN_009D42A0(&points.x1,&points.y1);
   FUN_009D42A0(&points.x2,&points.y2);
   FUN_009D42A0(&points.x3,&points.y3);
   r->context.FUN_00977FE0(r->x1,r->y1,r->x2,r->y2,&points.x1);
  }
 }
}


