#include <math.h>
#include "Math/VectorUA4f.h"
#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

extern CameraRigBehaviour* DAT_00c33ae4;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return DAT_00c33ae4;
    }
};
}

class CameraRig {
public:
    char pad0[0x90];
    Quaternion orientation;
    char pad1[0x100 - 0xA0];
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    unsigned int AddBehaviour(int kind, int key);
    void Update(float dt);
    void SetOrientation(Quaternion* q, float seconds, bool easeKind);
};

__forceinline Quaternion& AssignQuaternion(Quaternion& dst, const Quaternion& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
    return dst;
}

// FUNCTION: 0x006C4EC0
void CameraRig::SetOrientation(Quaternion* q, float seconds, bool easeKind)
{
    unsigned int i = AddBehaviour(1, 0);
    AssignQuaternion(behaviours.At(i)->targetOrientation, *q);
    behaviours.At(i)->progress = seconds;
    behaviours.At(i)->easeOrObject = easeKind;
    AssignQuaternion(behaviours.At(i)->startOrientation, orientation);
    if (seconds == 0.0f) {
        Update(0.0f);
        return;
    }
    behaviours.At(i)->fromValue = 0.0f;
    float duration = 0.0f;
    if (!easeKind) {
        float c = Math::VectorUA4f::Dot4(&orientation.x, &q->x) < 1.0f
            ? Math::VectorUA4f::Dot4(&orientation.x, &q->x)
            : 1.0f;
        duration = (float)((float)acos((double)c) * 57.29582595825195);
    }
    behaviours.At(i)->duration = duration;
}
