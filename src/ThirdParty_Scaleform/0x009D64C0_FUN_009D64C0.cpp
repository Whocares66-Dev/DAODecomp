#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Item;
struct ItemV {
 void* pad0[37]; int (__thiscall *type)(Item*); void* pad98[36];
 int (__thiscall *get128)(Item*); int (__thiscall *get12c)(Item*); int (__thiscall *get130)(Item*); void* pad134;
 void (__thiscall *set138)(Item*,int); void (__thiscall *set13c)(Item*,const void*,int,int,int); bool (__thiscall *get140)(Item*); void (__thiscall *call144)(Item*); void (__thiscall *call148)(Item*); void* pad14c;
 void (__thiscall *call150)(Item*,wchar_t*,int); void (__thiscall *call154)(Item*,wchar_t*,int); void (__thiscall *call158)(Item*,int); void* pad15c[2]; void (__thiscall *call164)(Item*,int);
};
struct RefV { void (__thiscall *add)(Item*); void (__fastcall *release)(Item*,int); };
struct Item {
 virtual void vf0();
 virtual void vf4();
 virtual void vf8();
 virtual void vfC();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54();
 virtual void vf58();
 virtual void vf5C();
 virtual void vf60();
 virtual void vf64();
 virtual void vf68();
 virtual void vf6C();
 virtual void vf70();
 virtual void vf74();
 virtual void vf78();
 virtual void vf7C();
 virtual void vf80();
 virtual void vf84();
 virtual void vf88();
 virtual void vf8C();
 virtual void vf90();
 virtual int type();
 virtual void vf98();
 virtual void vf9C();
 virtual void vfA0();
 virtual void vfA4();
 virtual void vfA8();
 virtual void vfAC();
 virtual void vfB0();
 virtual void vfB4();
 virtual void vfB8();
 virtual void vfBC();
 virtual void vfC0();
 virtual void vfC4();
 virtual void vfC8();
 virtual void vfCC();
 virtual void vfD0();
 virtual void vfD4();
 virtual void vfD8();
 virtual void vfDC();
 virtual void vfE0();
 virtual void vfE4();
 virtual void vfE8();
 virtual void vfEC();
 virtual void vfF0();
 virtual void vfF4();
 virtual void vfF8();
 virtual void vfFC();
 virtual void vf100();
 virtual void vf104();
 virtual void vf108();
 virtual void vf10C();
 virtual void vf110();
 virtual void vf114();
 virtual void vf118();
 virtual void vf11C();
 virtual void vf120();
 virtual void vf124();
 virtual int get128();
 virtual int get12c();
 virtual int get130();
 virtual void vf134();
 virtual void set138(int);
 virtual void set13c(const void*,int,int,int);
 virtual bool get140();
 virtual void call144();
 virtual void call148();
 virtual void vf14C();
 virtual void call150(wchar_t*,int);
 virtual void call154(wchar_t*,int);
 virtual void call158(int);
 virtual void vf15C();
 virtual void vf160();
 virtual void call164(int);
 int unk4; RefV* ref; char padC[8]; char unk14[1]; };
struct Logger { void* pad[3]; Item* (__thiscall *get)(Logger*,int); };
struct Context { char pad0[16]; Logger* logger; char pad14[0xadc]; void* (__stdcall *getContext)(void*); int (__stdcall *releaseContext)(void*,void*); char padAF8[4]; int (__stdcall *composition)(void*,int,void*,int); char padB00[12]; int available; int error; Item** FUN_009AE9F0(Item**); int FUN_009D64C0(void*); };
struct Event { int pad[2]; int kind; unsigned msg; int wparam; int lparam; void* hwnd; };
extern const int DAT_00ADEF14;
void FUN_0090C4A0(char*, const char*, int);
Item** __fastcall FUN_00966F30(Context*,void*,Item**);
// Handles Korean IME composition messages.
// FUNCTION: 0x009D64C0
int Context::FUN_009D64C0(void* p) {
 Event* e=(Event*)p; Item* __restrict item; union { Item* out; unsigned flags; struct { wchar_t first, second; } text; } local; wchar_t buf[20];
 if (!available) { int err=error; if(err) { Item* log=logger->get((Logger*)&logger,4); if(log) { log->ref->release(log,0); FUN_0090C4A0(log->unk14,"Error: IMM32.DLL is not available, error code = 0x%X\n",err); } error=0; } return 0; }
 if(e->kind==1) goto unhandled;
 void* hwnd=e->hwnd;
 if (((unsigned)GetKeyboardLayout(0)&0xffff)!=0x412) return 0;
 switch(e->msg) {
 case 0x10e:
  FUN_009AE9F0(&local.out); if(!local.out) goto done; item=local.out; if(!item) goto done; _ReadWriteBarrier(); if(item->type()!=4) goto releaseOne; { item->ref->add(item); if(item->get140()) { item->set138(0); item->call148(); } } goto releaseTwo;
 case 0x10d:
  FUN_009AE9F0(&local.out); if(!local.out) goto done; item=local.out; if(!item) goto done; _ReadWriteBarrier(); if(item->type()!=4) goto releaseOne; { item->ref->add(item); if(item->get140()) { item->set13c(&DAT_00ADEF14,item->get12c(),item->get130(),-1); item->call144(); } } goto releaseTwo;
 case 0x10f:
  FUN_009AE9F0(&local.out); if(!local.out) goto done; item=local.out; if(!item) goto done; _ReadWriteBarrier(); if(item->type()!=4) goto releaseOne; { item->ref->add(item); if(item->get140()) { int wp=e->wparam; local.flags=e->lparam; if(local.flags&0x800) { void* ctx=getContext?getContext(hwnd):0; unsigned len=composition?composition(ctx,0x800,0,0):0; int r=composition?composition(ctx,0x800,buf,len):0; if(r!=-1 && r!=-2) { buf[len/2]=0; item->set138(0); } if(releaseContext) releaseContext(hwnd,ctx); item->call150(buf,-1); } if((local.flags&0x2000) && (local.flags&0x4000)) { local.text.first=(wchar_t)wp; local.text.second=0; item->set138(1); int v=item->get128(); item->call158(v); item->call154(&local.text.first,1); item->call164(0); } } } goto releaseTwo;
 case 0x286: goto done;
 default: goto unhandled;
 }
releaseTwo:
 item->ref->release(item,0);
releaseOne:
 item->ref->release(item,0);
done:
 return 2;
unhandled:
 return 0;
}


