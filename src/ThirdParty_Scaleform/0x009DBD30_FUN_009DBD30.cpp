struct Rect { float a,b,c,d; };
struct Matrix { float v[6]; };
struct Color { int v[8]; };
struct Context { int a,b,c; Matrix m; Color color; int d,e,f; };
struct GFxShapeBase {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
 virtual void bounds(Rect*); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void render(Context*);
 Rect rect; char pad14[0x18]; unsigned char flags; char pad2d[0x33]; int unk60; char pad64[8]; int unk6c;
 void Display(Context*, int, int);
};
struct Object { char pad[0x10]; GFxShapeBase* shape; void FUN_009DBC80(int); void FUN_009DBD30(int, Matrix*, Color*, int, int); };
// Updates the shape bounds and displays it using the supplied rendering state.
// FUNCTION: 0x009DBD30
void Object::FUN_009DBD30(int a, Matrix* m, Color* c, int d, int e) {
 FUN_009DBC80(0);
 GFxShapeBase* s = shape;
 if (s->unk60 || s->unk6c) {
  if (!(s->flags & 0x10)) {
   Rect r; s->bounds(&r); float b=r.b, c=r.c, d=r.d; Rect* dest=&shape->rect; dest->a=r.a; dest->b=b; dest->c=c; dest->d=d; shape->flags |= 0x10;
  }
  Context ctx; ctx.a=a; ctx.b=0; ctx.c=0; ctx.m.v[0]=m->v[0]; ctx.m.v[1]=m->v[1]; ctx.m.v[2]=m->v[2]; ctx.m.v[3]=m->v[3]; ctx.m.v[4]=m->v[4]; ctx.m.v[5]=m->v[5]; ctx.color=*c; ctx.d=d; ctx.e=0; ctx.f=0;
  shape->render(&ctx); shape->Display(&ctx,e,0);
 }
}

