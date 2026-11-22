#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)
#include "ChunkPool.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<> class ECDynArray<CameraRigBehaviour* const> : public ECDynArray<CameraRigBehaviour*> {
public:
    void RemoveAt(unsigned int index);
};
}

#pragma comment(linker, "/alternatename:?RemoveAt@?$ECDynArray@QAVCameraRigBehaviour@@@ECBase@@QAEXI@Z=?RemoveAt@?$ECDynArray@I@ECBase@@QAEXI@Z")

class CameraRig {
public:
    char pad0[0xBC];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour* const> behaviours;
    void RemoveBehaviour(int kind, int key);
};

// FUNCTION: 0x006C3960
void CameraRig::RemoveBehaviour(int kind, int key)
{
    int iVar1 = key;
    for (unsigned int index = 0; index < behaviours.size(); index++) {
        if ((*behaviours[index])->key == iVar1) {
            if ((*behaviours[index])->kind == kind) {
                key = (int)(*behaviours[index]);
                behaviours.RemoveAt(index);
                behaviourPool.Release((unsigned int*)&key);
            }
        }
    }
}
