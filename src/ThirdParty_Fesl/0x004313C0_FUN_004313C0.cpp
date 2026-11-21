#include <string.h>
namespace Fesl { struct FeslDate { int a,b; FeslDate(); FeslDate& FUN_0041D9A0(const FeslDate&); }; }
struct FUN_004313C0_Fields {
 char a[128], b[32], c[128], d[4], e[4], f[32];
 Fesl::FeslDate date;
 char g[0x338-0x150]; int h; char i,j;
 FUN_004313C0_Fields(const char*,const char*,const Fesl::FeslDate*,const char*,const char*,const char*,char,char);
};
// Initializes fields and copies optional strings and date.
// FUNCTION: 0x004313C0
FUN_004313C0_Fields::FUN_004313C0_Fields(const char* p1,const char* p2,const Fesl::FeslDate* p3,const char* p4,const char* p5,const char* p6,char p7,char p8) {
 i=p7; j=p8;
 a[0]=0; b[0]=0; c[0]=0; d[0]=0; e[0]=0; f[0]=0;
 if(p1) strncpy(a,p1,128);
 if(p2) strncpy(b,p2,32);
 if(p6) strncpy(c,p6,128);
 if(p5) strncpy(d,p5,4);
 if(p3) date.FUN_0041D9A0(*p3);
 if(p4) strncpy(f,p4,32);
 g[0]=0; g[0x33]=0; g[0x66]=0; g[0xe6]=0; g[0x166]=0; g[0x1a6]=0; h=1;
}
