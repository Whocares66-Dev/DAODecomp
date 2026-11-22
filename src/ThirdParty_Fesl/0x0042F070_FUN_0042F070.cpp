#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
struct Logger { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void output(const char*); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual bool enabled(); }; extern Logger* DAT_00C1D9E8;
extern struct { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void release(void*, int); } *DAT_00C1D9E0;
namespace DirtySDK { int TagFieldGetDelim(unsigned char*, unsigned char*, int, unsigned char*); }

struct Wrapper { char* begin; char* end; char* limit; char* unkC; char* initial; void FUN_0042ECE0(const char*);  };
char** __fastcall FUN_0042E6E0(char**, void*, const char*, const char*);
typedef char** (__thiscall *Append)(Wrapper*, const char*, const char*);
struct Buffers { int lineData[64]; int tempData[96]; };
// Formats a FESL message for logging.
// FUNCTION: 0x0042F070
void FUN_0042F070(int* msg, const char* prefix) {
 if (!DAT_00C1D9E8 || !DAT_00C1D9E8->enabled()) return;
 struct { Wrapper w; Buffers b; } local;
 local.w.initial=((char*)local.b.lineData); local.w.end=((char*)local.b.lineData); local.w.begin=((char*)local.b.lineData); local.w.limit=((char*)local.b.tempData); ((char*)local.b.lineData)[0]=0;
 if(prefix) { sprintf(((char*)local.b.tempData),"%s ",prefix); ((Append)FUN_0042E6E0)(&local.w, ((char*)local.b.tempData),((char*)local.b.tempData)+strlen(((char*)local.b.tempData))); }
 if((unsigned)msg[1] & 0x80000000) { if(msg[1] & 0x40000000) local.w.FUN_0042ECE0("req "); else local.w.FUN_0042ECE0("res "); }
 char a=(char)(msg[0]>>24), c=(char)(msg[0]>>16), d=(char)(msg[0]>>8), e=(char)msg[0];
 if(isprint(a)&&isprint(c)&&isprint(d)&&isprint(e)) { sprintf(((char*)local.b.tempData),"%c%c%c%c ",a,c,d,e); local.w.FUN_0042ECE0(((char*)local.b.tempData)); }
 else { sprintf(((char*)local.b.tempData),"0x%02x%02x%02x%02x ",a,c,d,e); ((Append)FUN_0042E6E0)(&local.w, ((char*)local.b.tempData),((char*)local.b.tempData)+strlen(((char*)local.b.tempData))); }
 if(msg[1]) { sprintf(((char*)local.b.tempData),"0x%08x ",msg[1]); ((Append)FUN_0042E6E0)(&local.w, ((char*)local.b.tempData),((char*)local.b.tempData)+strlen(((char*)local.b.tempData))); }
 ((Append)FUN_0042E6E0)(&local.w, "{","{"+1);
 unsigned char* p=(unsigned char*)msg[2]; unsigned char* value=(unsigned char*)(((char*)local.b.tempData)+256); bool first=true; int n=DirtySDK::TagFieldGetDelim(p,value,128,(unsigned char*)"");
 while(n) { sprintf(((char*)local.b.tempData),"%s%.127s",first ? "" : ", ",value); if((unsigned)(local.w.end-local.w.begin+strlen(((char*)local.b.tempData))) >= (unsigned)(local.w.limit-local.w.begin-1)) { DAT_00C1D9E8->output(local.w.begin); if(local.w.begin!=local.w.end) { *local.w.begin=0; local.w.end=local.w.begin; } } ((Append)FUN_0042E6E0)(&local.w, ((char*)local.b.tempData),((char*)local.b.tempData)+strlen(((char*)local.b.tempData))); p+=n; if(*p=='\n') { ++p; first=false; } else first=true; n=DirtySDK::TagFieldGetDelim(p,value,128,(unsigned char*)""); }
 ((Append)FUN_0042E6E0)(&local.w, "}\n","}\n"+2); DAT_00C1D9E8->output(local.w.begin);
 if(local.w.limit-local.w.begin>1) { char* allocated=local.w.begin; if(allocated && allocated!=local.w.initial) { if(!DAT_00C1D9E0) printf("no FESL allocator defined\n"); if(DAT_00C1D9E0) DAT_00C1D9E0->release(allocated,0); else free(allocated); } }
}






