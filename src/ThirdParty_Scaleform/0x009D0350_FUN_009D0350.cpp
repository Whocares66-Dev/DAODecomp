#include "GFxResource.h"
#include "GRefCountBaseImpl.h"
class GMatrix2D { public: float a,b,c,d,e,f; void SetIdentity(); void SetInverse(const GMatrix2D&); GMatrix2D& Append(const GMatrix2D&); GMatrix2D& Prepend(const GMatrix2D&); };
class GFxResourceLib; class Factory;
class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); GFxResource* FUN_00960910(int*); };
class RefHolder { public: int type; GFxResource* value; void* FUN_0095BAC0(GRefCountBaseImpl*); };
GRefCountBaseImpl* __fastcall FUN_009D0190(void*, void*, GFxResourceLib*, int, Factory*, int, int, char);
class Image { public: virtual void f0(); virtual unsigned f1(); virtual void f2(); virtual void* f3(int); };
struct Resource { char pad[12]; Image* image; };
struct Context { int* p0; int p4; int p8; Factory* factory; int p10; int p14; GFxResourceLib* lib; SlotOwner* owner; };
struct Result { void* image; GMatrix2D matrix; int x,y; };
class FUN_009D0350_Class { public: unsigned char type; char pad[3]; void* source; RefHolder holder; GMatrix2D matrix; bool FUN_009D0350(Result*, Context*, float, GMatrix2D*); };
__forceinline GFxResource* ResolveResource(RefHolder* h, SlotOwner* owner) { if (!h->type) return h->value; GFxResource* local[2]={0,0}; owner->FUN_0090D660(local,(unsigned)h->value); GFxResource* res=local[0]; if(res) res->Release(); return res; }
// Resolves an image resource and computes its texture transform.
// FUNCTION: 0x009D0350
bool FUN_009D0350_Class::FUN_009D0350(Result* out, Context* ctx, float scale, GMatrix2D* extra) {
 int value=ctx->p0[5];
 GMatrix2D m; m.SetIdentity(); GMatrix2D tmp;
 if(type & 0x10) {
  RefHolder* h=&holder;
  GFxResource* res=ResolveResource(h, ctx->owner);
  if(!res) {
   if(h->type==1) return false;
   int e=ctx->p14; int d=(int)ctx->p0; Factory* c=ctx->factory; int a=ctx->p8; GFxResourceLib* b=ctx->lib; res=(GFxResource*)((GRefCountBaseImpl* (__thiscall *)(void*, GFxResourceLib*, int, Factory*, int, int, char))FUN_009D0190)(source,b,a,c,d,e,0);
   if(!res) return false;
   h->FUN_0095BAC0((GRefCountBaseImpl*)res); res->Release();
  }
  Image* image=((Resource*)res)->image; if(!image) return false;
  out->image=image->f3(value); out->x=1; out->y=1; GMatrix2D* dest=&out->matrix; dest->SetIdentity();
  if(type==0x10) {
   ((volatile GMatrix2D*)dest)->a*=0.0078125; ((volatile GMatrix2D*)dest)->b*=0.0078125; ((volatile GMatrix2D*)dest)->c*=0.0078125; ((volatile GMatrix2D*)dest)->d*=0.0078125; ((volatile GMatrix2D*)dest)->e*=0.0078125; ((volatile GMatrix2D*)dest)->f*=0.0078125;
   dest->c+=128.0; dest->f+=0.0;
  } else {
   unsigned n=image->f1(); float half=(float)n*0.5; float factor=1.0f/(float)(0x8000u/(n-2));
   ((volatile GMatrix2D*)dest)->a*=factor; ((volatile GMatrix2D*)dest)->b*=factor; ((volatile GMatrix2D*)dest)->c*=factor; ((volatile GMatrix2D*)dest)->d*=factor; ((volatile GMatrix2D*)dest)->e*=factor; ((volatile GMatrix2D*)dest)->f*=factor;
   dest->c+=half; dest->f+=half;
  }
  m.a=matrix.a; m.b=matrix.b; m.c=matrix.c; m.d=matrix.d; m.e=matrix.e; m.f=matrix.f; if(extra) m.Append(*extra); tmp.SetIdentity(); tmp.SetInverse(m); dest->Prepend(tmp);
  tmp.a=scale; tmp.b=0; tmp.c=0; tmp.d=0; tmp.f=0; tmp.e=scale; dest->Prepend(tmp); return true;
 }
 if (type&0x40) {
 GFxResource* resource=ctx->owner->FUN_00960910((int*)&holder);
 if (!resource) return false;
 Image* image=((Resource*)resource)->image; if(!image) return false;
 void* p=image->f3(value); if(!p) return false;
 int x=0,y=1; switch(type) {case 0x40:x=0;y=1;break;case 0x41:x=1;y=1;break;case 0x42:x=0;y=0;break;case 0x43:x=1;y=0;break;}
 m.a=matrix.a; m.b=matrix.b; m.c=matrix.c; m.d=matrix.d; m.e=matrix.e; m.f=matrix.f; if(extra) m.Append(*extra); out->image=p; GMatrix2D* dest=&out->matrix; dest->SetInverse(m);
 tmp.a=scale; tmp.b=0; tmp.c=0; tmp.d=0; tmp.f=0; tmp.e=scale; dest->Prepend(tmp); out->x=x;out->y=y;return true; } return false;

}







