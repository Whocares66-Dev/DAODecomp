#include <string.h>
void FUN_004226B0();
typedef void (__thiscall *ReleaseResource)(void*, int);

// Clears the object's fields, releasing its current resource first.
// FUNCTION: 0x00426F60
void __fastcall FUN_00426F60(int* p)
{
    if (p[0x15]) ((ReleaseResource)&FUN_004226B0)((void*)p[0x15], 1);
    p[1]=0; p[0]=0; p[0xe]=0; p[0xf]=0; p[0x14]=0; p[0x15]=0; p[0x13]=0;
    p[8]=0; p[9]=0; memset(p+10,0,16);
    p[2]=0; p[3]=0; memset(p+4,0,16); p[0x16]=0;
}

