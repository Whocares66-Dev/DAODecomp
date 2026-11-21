#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();



namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < Size()) return (*this)[i];
        return s_default;
    }
    void RemoveAt(unsigned int index);
};
}

template<int N> class ChunkPool {
public:
    char pad[0x44];
    void Release(void** record);
};

class CameraRig {
public:
    char pad0[0xBC];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    void RemoveBehaviour(int kind, int key);
};

// FUNCTION: 0x006C3960
void CameraRig::RemoveBehaviour(int kind, int key)
{
    int iVar1 = key;
    for (unsigned int index = 0; index < behaviours.Size(); index++) {
        if (behaviours.At(index)->key == iVar1) {
            if (behaviours.At(index)->kind == kind) {
                key = (int)behaviours.At(index);
                behaviours.RemoveAt(index);
                behaviourPool.Release((void**)&key);
            }
        }
    }
}
