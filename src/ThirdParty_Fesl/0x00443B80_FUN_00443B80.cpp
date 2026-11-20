#include <string.h>
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct Out { int f[7]; };
struct Src { int pad[9]; int unk24; };
struct Sink { virtual void v0(); virtual void v1(); virtual void v2(Src*, void*, int, int); };
struct Mid { virtual Sink* v0(); };
struct Top { virtual void v0(); virtual Mid* v1(); };
void FUN_00431FA0();
Top* FUN_0041E250();
struct Blob { Out* FUN_00442CE0(int, int); };
struct __multiple_inheritance Fesl_Holder;
struct Cb {
 void (*fn)(); Fesl_Holder* owner; void (Fesl_Holder::*fn2)(); int* result; int unk2;
 Cb(Fesl_Holder* o, void (Fesl_Holder::*f)()) {
 memset(&fn2, 0, 16); owner=o; fn=FUN_00431FA0; fn2=f;
 }
};
struct Fesl_Holder {
 int pad[64]; Blob blob;
 void FUN_004438B0();
 void FUN_00443B80(Src*, const int*);
};
__forceinline int* Dispatch(Sink* s, Src* src, Fesl_Holder* owner, void (Fesl_Holder::*fn)()) {
 Cb cb(owner, fn);
 s->v2(src, &cb, 0, 10000);
 return cb.result;
}
// Submits a member callback and copies six caller-supplied words into a new record.
// FUNCTION: 0x00443B80
void Fesl_Holder::FUN_00443B80(Src* src, const int* values) {
 Out* out=blob.FUN_00442CE0(-1,0);
 Dispatch(FUN_0041E250()->v1()->v0(),src,this,&Fesl_Holder::FUN_004438B0);
 out->f[6]=src->unk24; const int* p=values;
 out->f[0]=p[0]; out->f[1]=p[1]; out->f[2]=p[2];
 out->f[3]=p[3]; out->f[4]=p[4]; out->f[5]=p[5];
}




