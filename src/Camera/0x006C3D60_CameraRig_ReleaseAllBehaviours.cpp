namespace ECBase {
template<class T> class ECDynArray;
template<> class ECDynArray<unsigned int> {
public:
    int pad0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    void Clear(bool freeMemory);
};
}
#include "ChunkPool.h"  // verified class header (tools/adopt.py)
class CameraRig {
public:
    int pad0[0xBC/4];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    void ReleaseAllBehaviours();
};
// FUNCTION: 0x006C3D60
void CameraRig::ReleaseAllBehaviours()
{
    ECBase::ECDynArray<CameraRigBehaviour*>* arr = &behaviours;
    unsigned count = arr->size();
    for (unsigned i=0; i<count; ++i) {
        behaviourPool.Release((unsigned int*)arr->At(i));
    }
    ((ECBase::ECDynArray<unsigned int>*)arr)->Clear(false);
}



