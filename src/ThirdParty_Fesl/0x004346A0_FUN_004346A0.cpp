#include <string.h>
struct Fields { int a,b; };
struct Pair { char* name; int error; };
namespace Fesl { class Allocator { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* Alloc(int,int); virtual void Free(void*,int); static Allocator* GetInstance(); }; }
struct Context { char pad0[0x30]; int fallback[16]; int* target; char pad74[8]; struct Info { char pad[12]; int value; }* info; };
struct Object { int unk0; Context* context; char pad8[16]; bool flag; };
bool __fastcall FUN_00421970(Fields*, void*, char*, int*, int);
void FUN_00431FC0(); void FUN_00432020();
void __fastcall FUN_00438090(int*, int, void(*)(), int);
void __fastcall FUN_004380E0(int*, void*, void(*)(), int, int, Pair*);
int FUN_0041E7E0(int,int,int);
// Parses response fields and dispatches the result.
// FUNCTION: 0x004346A0
int __fastcall FUN_004346A0(Object* self, void*, int input) {
 bool dispatch; struct { int error; int result; } status; Fields fields; fields.b=0; fields.a=input; int count=0; status.error=0; dispatch=true; status.result=0x15; struct Storage { int names[32]; char* allocated[32]; Pair pairs[32]; } storage; char* names=(char*)storage.names; self->flag=false;
 while (((bool (__thiscall *)(Fields*,char*,int*,int))FUN_00421970)(&fields,names,&status.error,128)) {
  if (!_stricmp(names,"parentalEmail")) self->flag=true;
  else if (!_stricmp(names,"dob")) {
   if (status.error==15) { self->flag=true; dispatch=false; break; }
   if (status.error==16) { status.result=-165; dispatch=false; break; }
  }
  int len=strlen(names)+1;
  char* p=(char*)Fesl::Allocator::GetInstance()->Alloc(len,2);
  storage.allocated[count]=p;
  char* src=names; char* dst=p; char ch; do { ch=*src++; *dst++=ch; } while (ch);
  storage.pairs[count].name=p; storage.pairs[count].error=status.error;
  if (++count>=32) break;
 }
 if (self->flag) { Context* c=self->context; int value=c->info->value; ((void (__thiscall *)(int*,void(*)(),int))FUN_00438090)(c->target ? c->target : c->fallback,FUN_00431FC0,value); }
 if (dispatch) { int result=status.result; if (result==0xa0 || result==0xa3) FUN_0041E7E0(0x41434354,0x45525252,result); Context* c=self->context; ((void (__thiscall *)(int*,void(*)(),int,int,Pair*))FUN_004380E0)(c->target ? c->target : c->fallback,FUN_00432020,result,count,storage.pairs); }
 for (int i=0;i<count;i++) Fesl::Allocator::GetInstance()->Free(storage.allocated[i],2);
 return status.result;
}




