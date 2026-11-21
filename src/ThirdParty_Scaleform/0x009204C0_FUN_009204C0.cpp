#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

int** __fastcall FUN_0090F280(int**);
int __stdcall FUN_0090F000(char*, char*);
struct StringField { void FUN_0090F6E0(char*); };
// Initializes the object, retains two references, and optionally sets its string.
// FUNCTION: 0x009204C0
void* __fastcall FUN_009204C0(void* p, void*, int a, GRefCountBaseImpl* b, char* c, int d, GRefCountBaseImpl* e)
{
    int* q = (int*)p;
    q[0]=1; q[1]=a; q[2]=d;
    FUN_0090F280((int**)(q + 3));
    *(float*)(q + 4) = 1.0f;
    if (b) b->AddRef();
    q[5] = (int)b;
    if (e) e->AddRef();
    q[6] = (int)e;
    if (c) {
        void* obj = *(void**)((char*)b + 12);
        char* s = (*(char* (__thiscall **)(void*))(*(int*)obj + 0x38))(obj);
        if (FUN_0090F000(s, c)) ((StringField*)(q + 3))->FUN_0090F6E0(c);
    }
    return p;
}


