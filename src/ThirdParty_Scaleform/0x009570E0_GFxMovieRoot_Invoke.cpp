#include <float.h>
#include <stdarg.h>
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
 unsigned char FUN_0094E9A0(const char*, void*, Value*, const char*, va_list*);
 void FUN_00954910(void*, Value*, void*);
 unsigned char Invoke(const char*, void*, const char*, ...);
};
typedef void (__thiscall *FirstCallback)(void*);
typedef void (__fastcall *SecondCallback)(void*, int);
extern unsigned char __cdecl FUN_0093DC70(int, int, void*, void*, int, int);
unsigned char __fastcall FUN_00966570(char* obj, int, int a, int b, int c, int d) {
 void* p;
 if(obj) { (**(FirstCallback**)(obj+8))(obj); p=obj+0x6c; } else p=0;
 unsigned char result=FUN_0093DC70(a,b,p,obj+0xc4,c,d);
 if(obj) (*(SecondCallback**)(obj+8))[1](obj,0);
 return result;
}
// FUNCTION: 0x009570E0
unsigned char GFxMovieRoot::Invoke(const char* name, void* result, const char* fmt, ...)
{
 if(!unk24) return 0;
 unsigned saved, temp;
 _controlfp_s(&saved,0,0);
 _controlfp_s(&temp,0,0x30000);
 Value v; v.type=0;
 unsigned char ok;
 void* p;
 if(unk9EC && (p=FUN_009560D0(name)) != 0)
   ok=FUN_0094E9A0(name,p,&v,fmt,(va_list*)(&fmt+1));
 else
   ok=FUN_00966570((char*)unk24,(int)&v,(int)name,(int)&v,(int)fmt,(int)(&fmt+1));
 if(ok && result) { unk9D8->unk18=0; FUN_00954910(unk24->f23(),&v,result); }
 if(v.type>=5) v.FUN_00983360();
 _controlfp_s(&temp,saved,0x30000);
 return ok;
}

