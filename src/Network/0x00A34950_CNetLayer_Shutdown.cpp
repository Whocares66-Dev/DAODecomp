// Candidate for 0x00A34950 CNetLayer::Shutdown.

#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)
class CClientExoApp;
class CNetLayerInternal {
public:
    ~CNetLayerInternal();
};



class CNetLayerWindow {
public:
    void ReleaseAllFrames();
    int pad0[0x950 / 4];
};

namespace ECMemory {
    void __cdecl operator_delete(void* p);
}

#define DAOH_HAS_CNetLayerWindow
#include <CNetLayer.h>

// FUNCTION: 0x00A34950
int CNetLayer::Shutdown()
{
    if (initialized == 0)
        return 0;
    if (sessionOpen == 1)
        EndSession();
    CNetLayerWindow* w = windows;
    for (int i = 4; i != 0; --i) {
        w->ReleaseAllFrames();
        w++;
    }
    CNetLayerBufferPool* p = bufferPool;
    if (p != 0) {
        p->~CNetLayerBufferPool();
        ECMemory::operator_delete(p);
    }
    CNetLayerInternal* q = internal;
    if (q != 0) {
        q->~CNetLayerInternal();
        ECMemory::operator_delete(q);
    }
    initialized = 0;
    return 1;
}
