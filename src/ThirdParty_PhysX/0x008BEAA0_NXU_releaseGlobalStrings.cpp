// Candidate for 0x008BEAA0 NXU::releaseGlobalStrings. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ECMemory {
public:
    static void __cdecl Free(void* p);
};

extern void* DAT_00C3DFF4;
extern int DAT_00C3DFF8;
extern int DAT_00C3DFFC;

namespace NXU { void releaseGlobalStrings(void); }

// FUNCTION: 0x008BEAA0
void NXU::releaseGlobalStrings(void) {
    void* p = DAT_00C3DFF4;
    while (p != 0) {
        void* next = *(void**)p;
        ECMemory::Free(p);
        p = next;
    }
    DAT_00C3DFF4 = 0;
    DAT_00C3DFF8 = 0;
    DAT_00C3DFFC = 0;
}
