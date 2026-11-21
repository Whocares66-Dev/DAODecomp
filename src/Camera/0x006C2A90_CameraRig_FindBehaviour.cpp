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

class CameraRig {
public:
    char pad0[0x100];
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    CameraRigBehaviour* FindBehaviour(int kind, int key);
};
// FUNCTION: 0x006C2A90
CameraRigBehaviour* CameraRig::FindBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.Size(); ++i) {
        if (behaviours.At(i)->key == key && behaviours.At(i)->kind == kind)
            return behaviours.At(i);
    }
    return 0;
}
