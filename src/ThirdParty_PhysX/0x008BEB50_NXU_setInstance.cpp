#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace NXU {
    void* getGlobalString(void* key);
    int findInstance(void* key);
    void setInstance(void* key, void* value);
}
void* __cdecl operator_new(unsigned int size);
extern void* DAT_00C3E000;
extern int DAT_00C3E004;
extern int DAT_00C3E008;

// FUNCTION: 0x008BEB50 NXU::setInstance
void NXU::setInstance(void* key, void* value) {
    if (findInstance(key) == 0) {
        void* globalString = getGlobalString(key);
        ++DAT_00C3E004;
        DAT_00C3E008 += 0xc;
        int* node = (int*)operator_new(0xc);
        void* head = DAT_00C3E000; void* v = *(void* volatile*)&value; _ReadWriteBarrier(); node[0] = (int)head;
        DAT_00C3E000 = node;
        node[1] = (int)globalString;
        node[2] = (int)v;
    }
}

