#include <float.h>
#include <intrin.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct State; void __fastcall FUN_00925520(State*);
struct RefObj { int pad[3]; int count; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); RefObj* FUN_009804E0(const wchar_t*); };
RefObj* __fastcall FUN_009804E0(void*, void*, const wchar_t*);
struct Context { char pad[0x23c]; FUN_009804B0Receiver strings; };
struct ExternalValue { int type; int pad; union { bool b; double n; const char* s; const wchar_t* w; }; };
struct FUN_00936CD0Receiver { void FUN_00936CD0(unsigned); };
struct Object { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual GASEnvironment* v23(); unsigned char FUN_00967F10(const char*, Value*, int); };
struct OutputState { char pad[0x18]; int unk18; };
class GFxMovieRoot { public: char pad0[0x24]; Object* unk24; char pad28[0x9d4-0x28]; Context* unk9D4; OutputState* unk9D8; char pad9DC[0x10]; int unk9EC;
 void* FUN_009560D0(const char*); bool FUN_00950A90(const char*,void*,Value*,int); void FUN_00954910(GASEnvironment*,Value*,void*); unsigned char Invoke(const char*,void*,ExternalValue*,int); };
__forceinline Value* push(State* s) { Value*& top = *reinterpret_cast<Value**>(s->pad); Value* end = *reinterpret_cast<Value**>(s->pad + 8); top++; if (top >= end) FUN_00925520(s); return top; }
__forceinline void restoreControl(unsigned flags) { unsigned tmp; _controlfp_s(&tmp,flags,0x30000); }
// FUNCTION: 0x00956E80
unsigned char GFxMovieRoot::Invoke(const char* name, void* result, ExternalValue* args, int count) {
 if (!unk24) return 0;
 unsigned int old; _controlfp_s(&old,0,0); { unsigned int tmp; _controlfp_s(&tmp,0,0x30000); }
 int valueStorage[4]; Value& value = *reinterpret_cast<Value*>(valueStorage); value.type=0;
 GASEnvironment* env=unk24->v23();
 for (int i=count-1; i>=0; --i) {
  ExternalValue& arg=args[i]; Value* p;
  switch(arg.type) {
  case 2: { bool b=arg.b; p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) { p->type=2; *reinterpret_cast<unsigned char*>(p->pad + 3)=b; } break; }
  case 1: p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) p->type=1; break;
  case 3: { double n=arg.n; p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) { p->type=3; *reinterpret_cast<double*>(p->pad + 3)=n; } break; }
  case 4: { RefObj* r=unk9D4->strings.FUN_009804B0(arg.s); ++r->count; p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) { p->type=5; *reinterpret_cast<RefObj**>(p->pad + 3)=r; ++r->count; } if(--r->count==0) r->FUN_009802B0(); break; }
  case 5: { const wchar_t* text=arg.w; _ReadWriteBarrier(); RefObj* r=unk9D4->strings.FUN_009804E0(text); ++r->count; p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) { p->type=5; *reinterpret_cast<RefObj**>(p->pad + 3)=r; ++r->count; } if(--r->count==0) r->FUN_009802B0(); break; }
  default: p=push(reinterpret_cast<State*>(&env->stack.pad[0])); if(p) p->type=0; break;
  }
 }
 void* target; unsigned char ok;
 if (unk9EC && (target=FUN_009560D0(name))!=0) ok=FUN_00950A90(name,target,&value,count); else ok=unk24->FUN_00967F10(name,&value,count);
 reinterpret_cast<FUN_00936CD0Receiver*>(&env->stack.pad[0])->FUN_00936CD0(count);
 if(ok && result) { unk9D8->unk18=0; FUN_00954910(env,&value,result); }
 if(value.type>=5) value.FUN_00983360();
 restoreControl(old); return ok;
}



