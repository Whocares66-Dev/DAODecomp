#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct MemberTable { int* table; bool FUN_0099C240(int* a, int* b); bool FUN_0099C290(int** a, int* b); };
struct GASObject { int unk0[2]; MemberTable memberTable; void vfunction8(int*, int*, int*); };
void __fastcall FUN_009808A0(int* self);
// Selects the member-table lookup path based on the environment byte at +4.
// FUNCTION: 0x0099D240
void GASObject::vfunction8(int* param_1, int* param_2, int* param_3) {
    MemberTable* object = &memberTable;
    if (*((unsigned char*)param_1 + 4) > 6) {
        object->FUN_0099C240(param_2, param_3);
        return;
    }
    int* volatile* pp = (int* volatile*)&param_2;
    int* v = *pp;
    int* node = (int*)*v;
    if (node[2] == 0) {
        *pp = v;
        FUN_009808A0(node);
    } else {
        *pp = v;
    }
    int* p3 = param_3;
    int* volatile* q = (int* volatile*)&param_2;
    int** a = (int**)q;
    object->FUN_0099C290(a, p3);
}

