// Candidate for 0x006C3E60 ChunkPool<160>::AcquireAndInit.

#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)


template <int N>
class ChunkPool {
public:
    void* Acquire();
    void* AcquireAndInit();
};

// FUNCTION: 0x006C3E60
template <int N>
void* ChunkPool<N>::AcquireAndInit()
{
    CameraRigBehaviour* obj = (CameraRigBehaviour*)Acquire();
    if (obj != 0) {
        obj->CameraRigBehaviour::CameraRigBehaviour();
    }
    return obj;
}

template void* ChunkPool<160>::AcquireAndInit();
