#include <stddef.h>
#include <new>
#include <string.h>
extern char* g_localeCodes[];
extern int DAT_00AE5394, DAT_00AE5494;
void* FUN_0041E210(size_t);
void* operator_new(unsigned int);
struct Thing { char data[0x340]; Thing() throw(); };

// Initializes locale, service objects, and buffers.
// FUNCTION: 0x00435070
char* __fastcall FUN_00435070(char* p) {
 char* src = g_localeCodes[0];
 *(int*)(p+0x10)=2; *(int*)(p+0x14)=0; p[0x18]=0; p[0x418]=0;
 *(volatile char*)(p+0x458)=0; *(volatile char*)(p+0x459)=0; p[0x45a]=0;
 if (!src) p[0x45a]=0; else strncpy((p+0x45a),src,16);
 int* a=(int*)FUN_0041E210(8);
 if(a) { a[1]=0; a[0]=(int)&DAT_00AE5394; } else a=0;
 *(int**)(p+0)=a;
 a=(int*)FUN_0041E210(8);
 if(a) { a[1]=0; a[0]=(int)&DAT_00AE5494; } else a=0;
 *(int**)(p+4)=a;
 a=(int*)FUN_0041E210(8);
 if(a) { a[1]=0; a[0]=(int)&DAT_00AE5494; } else a=0;
 *(int**)(p+8)=a;
 void* mem=operator_new(0x340);
 *(Thing**)(p+0xc)=mem ? new(mem) Thing : 0;
 p[0x46c]=0; p[0x86c]=0; *(int*)(p+0x92c)=0;
 return p;
}




