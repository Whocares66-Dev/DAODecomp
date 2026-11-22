// Candidate for 0x005C02D0 FMODFileCloseCallback.

#include "Resources.h"  // verified class header (tools/adopt.py)
class FMODStream {
public:
    virtual void Dispose(int freeMemory);
};



class FMODFileHandle {
public:
    ~FMODFileHandle();
    FMODStream* stream0;
    Resources unk4;
};

void operator_delete(void* p);

// FUNCTION: 0x005C02D0
int __stdcall FMODFileCloseCallback(FMODFileHandle* h, void* userData) {
    if (h == 0) {
        return (int)((char*)h + 0x25);
    }
    if (h->stream0 != 0) {
        h->stream0->Dispose(1);
    } else {
        h->unk4.Release();
    }
    h->~FMODFileHandle();
    operator_delete(h);
    return 0;
}
