#include <xmmintrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
class CameraRigBehaviour {
public:
    char pad0[0x10];
    __m128 targetOrOffset;
    __m128 startOrFocus;
    char pad1[0x90 - 0x30];
    unsigned int easeKind;
};
extern CameraRigBehaviour* DAT_00C33AE4;
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; T* end;
    __forceinline unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return DAT_00C33AE4;
    }
};
}
class CameraRig {
public:
    char pad0[0x100];
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    void RemoveBehaviour(int kind, int key);
    unsigned int AddBehaviour(int kind, int key);
    void StartLookAt(unsigned int objectId, __m128* offset, __m128* focus);
};
// FUNCTION: 0x006C4A00
void CameraRig::StartLookAt(unsigned int objectId, __m128* offset, __m128* focus)
{
    if (objectId == 0xffffffff && focus == 0) {
        RemoveBehaviour(3, 1);
        return;
    }
    unsigned int idx = AddBehaviour(3, 1);
    behaviours.At(idx)->easeKind = objectId;
    behaviours.At(idx)->targetOrOffset = *offset;
    if (focus != 0)
        behaviours.At(idx)->startOrFocus = *focus;
}
