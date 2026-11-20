#include <string.h>
struct Helper { void FUN_004226B0(int); };
struct Param { int pad0[21]; Helper* helper; int pad22; int unk58; };
struct Owner { int pad[4]; int unk10; void FUN_00425060(Param*); };
// Clears a record and releases its helper.
// FUNCTION: 0x00425060
void Owner::FUN_00425060(Param* p) {
    if (*reinterpret_cast<int*>(p) == unk10) unk10 = 0;
    if (p->helper) p->helper->FUN_004226B0(1);
    int* v = reinterpret_cast<int*>(p);
    v[1] = 0; v[0] = 0; v[14] = 0; v[15] = 0; v[20] = 0; v[21] = 0; v[19] = 0; v[8] = 0; v[9] = 0;
    int z = 0;
    memset(v+10, 0, 16); v[2] = z; v[3] = z; memset(v+4, 0, 16); v[22] = z;
}


