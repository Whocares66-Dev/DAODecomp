#include <intrin.h>
struct Resource;
struct ResourceOps { void (__fastcall *add)(Resource*); void (__fastcall *release)(Resource*, int); };
struct Resource { int unk0, unk4; ResourceOps* unk8; };
struct Loader { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void load(Resource**, const int*, int); };
extern int DAT_00B550C4;
struct Matrix { float v[6]; };
struct Context {
 Resource* a; int unk4; Resource* b; Resource* c; Resource* d; Resource* e; Resource* f; int unk1C; float unk20; Matrix matrix; int unk3C, unk40, unk44;
 void FUN_009D68A0(Loader*, Resource*, int, float, const Matrix*);
};
// Loads resources and initializes the associated state.
// FUNCTION: 0x009D68A0
void Context::FUN_009D68A0(Loader* loader, Resource* r, int x, float y, const Matrix* m) {
 Resource* p[5] = {0,0,0,0,0};
 loader->load(p, &DAT_00B550C4, 5);
 Resource* q = p[0]; if (a) a->unk8->release(a,0); a=q; _ReadWriteBarrier();
 q=p[1]; if (b) b->unk8->release(b,0); b=q; _ReadWriteBarrier();
 q=p[2]; if (c) c->unk8->release(c,0); c=q; _ReadWriteBarrier();
 q=p[3]; if (d) d->unk8->release(d,0); d=q; _ReadWriteBarrier();
 q=p[4]; if (e) e->unk8->release(e,0); e=q;
 if(r) r->unk8->add(r); if(f) f->unk8->release(f,0); f=r; (volatile float&)unk20=y;
 unk4=0; unk3C=0; unk44=0; unk40=0; unk1C=x;
 matrix.v[0]=m->v[0]; matrix.v[1]=m->v[1]; matrix.v[2]=m->v[2]; matrix.v[3]=m->v[3]; matrix.v[4]=m->v[4]; matrix.v[5]=m->v[5];
}


