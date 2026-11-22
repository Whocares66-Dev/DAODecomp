#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct RefObj { const char* text; int a,b; volatile int refs; void FUN_009802B0(); };
struct GASEnvironment;
struct Value { unsigned char type; char p1,p2,p3; RefObj* obj; void FUN_00983360(); };
#pragma pack(push,4)
struct GASValue { unsigned char type; char p1,p2,p3; double number; int extra; int* FUN_00983980(int*, GASEnvironment*, int) const; void FUN_00983360(); };
#pragma pack(pop)
struct RCPtr { unsigned* p; void FUN_0090F970(const char*); };
int** __fastcall FUN_0090F280(int**);
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Context { bool FUN_00982E20(int); char pad[4]; Value* result; char* object; char pad2[12]; GASEnvironment* env; };
struct StringView { const char* text; unsigned length; };
struct Manager { RefObj* FUN_009803E0(StringView); };
// Formats a color transform as a string.
// FUNCTION: 0x009C8570
void FUN_009C8570(Context* self) {
 if (!self->FUN_00982E20(0x12)) { ((FUN_00982E40*)self)->Run("ColorTransform",0,0); return; }
 char* obj = self->object ? self->object - 16 : 0;
 struct { RefObj *a,*b,*c,*d,*e,*f,*g,*h; } values;
 GASValue v;
 v.number=*(float*)(obj+0x30); v.type=3; v.FUN_00983980((int*)&values.a,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x38); v.type=3; v.FUN_00983980((int*)&values.b,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x40); v.type=3; v.FUN_00983980((int*)&values.c,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x48); v.type=3; v.FUN_00983980((int*)&values.d,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x34); v.type=3; v.FUN_00983980((int*)&values.e,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x3c); v.type=3; v.FUN_00983980((int*)&values.f,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x44); v.type=3; v.FUN_00983980((int*)&values.g,self->env,6); if(v.type>=5) v.FUN_00983360();
 v.number=*(float*)(obj+0x4c); v.type=3; v.FUN_00983980((int*)&values.h,self->env,6); if(v.type>=5) v.FUN_00983360();
 RCPtr s; FUN_0090F280((int**)&s);
 s.FUN_0090F970("(redMultiplier="); s.FUN_0090F970(values.a->text);
 s.FUN_0090F970(", greenMultiplier="); s.FUN_0090F970(values.b->text);
 s.FUN_0090F970(", blueMultiplier="); s.FUN_0090F970(values.c->text);
 s.FUN_0090F970(", alphaMultiplier="); s.FUN_0090F970(values.d->text);
 s.FUN_0090F970(", redOffset="); s.FUN_0090F970(values.e->text);
 s.FUN_0090F970(", greenOffset="); s.FUN_0090F970(values.f->text);
 s.FUN_0090F970(", blueOffset="); s.FUN_0090F970(values.g->text);
 s.FUN_0090F970(", alphaOffset="); s.FUN_0090F970(values.h->text); s.FUN_0090F970(")");
 Manager* m=(Manager*)*(char**)((char*)self->env+0x78);
unsigned* data=s.p; StringView view; view.length=*data & 0x7fffffff; view.text=(char*)(data+3); RefObj* result=((Manager*)((char*)m+0x23c))->FUN_009803E0(view);
 ++result->refs; Value* out=self->result; if(out->type>=5) out->FUN_00983360(); out->type=5; out->obj=result; ++result->refs; if(--result->refs==0) result->FUN_009802B0();
 unsigned* saved=s.p; if(InterlockedExchangeAdd((LONG*)(saved+2),-1)-1==0) GMemory::Free(saved);
 RefObj** it=&values.h+1; for(int i=7;i>=0;--i) { RefObj* item=*--it; if(--item->refs==0) item->FUN_009802B0(); }
}






