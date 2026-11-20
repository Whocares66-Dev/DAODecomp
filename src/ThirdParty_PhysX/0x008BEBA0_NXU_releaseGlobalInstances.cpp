namespace ECMemory { void __cdecl Free(void* p); }
extern int* DAT_00C3E000;
extern int DAT_00C3E004;
extern int DAT_00C3E008;

namespace NXU {
// FUNCTION: 0x008BEBA0
void releaseGlobalInstances() {
    int* p = DAT_00C3E000;
    while (p != 0) {
        int* next = (int*)*p;
        ECMemory::Free(p);
        p = next;
    }
    DAT_00C3E000 = 0;
    DAT_00C3E004 = 0;
    DAT_00C3E008 = 0;
}
}
