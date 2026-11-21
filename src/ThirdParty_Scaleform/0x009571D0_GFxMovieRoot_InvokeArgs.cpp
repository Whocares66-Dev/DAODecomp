#include <float.h>
struct Value { unsigned char type; int pad[3]; void FUN_00983360(); };
struct GFxSharedStateData {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
 virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
 virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
 virtual void f20(); virtual void f21(); virtual void f22(); virtual void* f23();
};
class GFxMovieRoot { public:
 char pad[0x24]; GFxSharedStateData* unk24; char pad28[0x9d8-0x28];
 struct { int pad[6]; int unk18; } *unk9D8;
 char pad9dc[0x10]; int unk9EC;
 void* FUN_009560D0(const char*);
 unsigned char FUN_0094E9A0(const char*, void*, Value*, const char*, void*);
 void FUN_00954910(void*, Value*, void*);
 unsigned char InvokeArgs(const char*, void*, const char*, void*);
};
unsigned char __fastcall FUN_00966570(char*, int, int, int, int, int);
// FUNCTION: 0x009571D0
unsigned char GFxMovieRoot::InvokeArgs(const char* name, void* result, const char* fmt, void* args)
{
 if (unk24) {
 unsigned saved, temp;
 _controlfp_s(&saved,0,0);
 _controlfp_s(&temp,0,0x30000);
 Value v; v.type=0;
 unsigned char ok;
 void* p;
 if (unk9EC && (p=FUN_009560D0(name)) != 0)
   ok=FUN_0094E9A0(name,p,&v,fmt,args);
 else
   ok=FUN_00966570((char*)unk24,(int)&v,(int)name,(int)&v,(int)fmt,(int)args);
 if (ok && result) { unk9D8->unk18=0; FUN_00954910(unk24->f23(),&v,result); }
 if (v.type>=5) v.FUN_00983360();
 _controlfp_s((unsigned*)&args,saved,0x30000);
 return ok;
 }
 return 0;
}

