#include <windows.h>

// Callee: stores a shared object's address into *p and bumps its refcount.
int** __fastcall FUN_0090F280(int** p);

struct Unk920600 {
    int* unk0;
    int* ref4;
    int* ref8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    bool flag20;
};

// Resets the object's fields, takes a reference in each of two members; returns this.
// FUNCTION: 0x00920600
Unk920600* __fastcall FUN_00920600(Unk920600* p)
{
    p->unk0 = 0;
    FUN_0090F280((int**)&p->ref4);
    FUN_0090F280((int**)&p->ref8);
    p->unkC = 0;
    p->unk10 = 0;
    p->unk14 = 0;
    p->unk18 = 0;
    p->flag20 = false;
    p->unk1C = -1;
    return p;
}
