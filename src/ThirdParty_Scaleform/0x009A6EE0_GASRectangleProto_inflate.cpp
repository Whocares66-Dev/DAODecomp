struct Argument;
struct Context;
struct Value { unsigned char type; char p1,p2,p3; int a,b,c; void FUN_00983360(); double FUN_00983A20(Context*); void FUN_00983480(const Value*); };
struct State { char pad[8]; char* object; char padC[12]; Context* context; int count; Value* FUN_00983430(unsigned); bool FUN_00982E20(int); void Run(const char*, int, int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct FUN_009A6860_Class { void FUN_009A6860(Argument*, double*); };
struct RectData { double a,b,c,d; };
struct Rect { void FUN_009A60A0(Context*, double*); };
class GASRectangleProto { public: static void inflate(void*); };
// FUNCTION: 0x009A6EE0
void GASRectangleProto::inflate(void* param) {
 State* p = (State*)param;
 struct { Value y, x; } values;
 Value& x = values.x; Value& y = values.y;
 x.type = 0; y.type = 0;
 if (p->count > 0) {
  x.FUN_00983480(p->FUN_00983430(0));
  if (p->count > 1) y.FUN_00983480(p->FUN_00983430(1));
 }
 if (!p->FUN_00982E20(0x11)) ((FUN_00982E40*)p)->Run("Rectangle",0,0);
 else {
  char* self = p->object ? p->object - 0x10 : 0;
  RectData rect;
  ((FUN_009A6860_Class*)self)->FUN_009A6860((Argument*)p->context, &rect.a);
  double dx = x.FUN_00983A20(p->context);
  double dy = y.FUN_00983A20(p->context);
  rect.a -= dx; rect.c += dx; rect.b -= dy; rect.d += dy;
  ((Rect*)self)->FUN_009A60A0(p->context, &rect.a);
 }
 if (y.type < 5) { if (x.type >= 5) x.FUN_00983360(); }
 else { y.FUN_00983360(); if (x.type >= 5) x.FUN_00983360(); }
}


