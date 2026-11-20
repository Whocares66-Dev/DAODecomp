#include <string.h>
struct Node { int unk0; Node* unk4; int pad8[3]; int unk14; int* FUN_00980540(int, int, const char*, int); };
struct X { Node* unk0; int* FUN_00980830(int*, const char*); };
// Finds or creates an entry for a string and increments its reference count.
// FUNCTION: 0x00980830
int* X::FUN_00980830(int* out, const char* s) {
    int n = (int)strlen(s);
    Node* p = unk0;
    Node* target = p->unk4;
    int* v = target->FUN_00980540(p->unk0, p->unk14, s, n);
    ++v[3]; *out = (int)v; return out;
}

