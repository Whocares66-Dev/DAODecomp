extern "C" void __cdecl _invalid_parameter_noinfo();
struct CameraRigBehaviour {
    char pad0[0x80];
    float blendProgress, blendDuration, fromValue, toValue;
    int easeKind;
};
extern CameraRigBehaviour* DAT_00c33ae4;
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; T* end;
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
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
    char pad0[0xa0]; float fieldOfViewDegrees;
    char pad1[0x5c];
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    void RemoveBehaviour(int kind, int key);
    unsigned AddBehaviour(int kind, int key);
    void SetFOV(float fov, float seconds, int easeKind);
};
// FUNCTION: 0x006C4B20
void CameraRig::SetFOV(float fov, float seconds, int easeKind) {
    if (seconds == 0.0f) {
        fieldOfViewDegrees = fov;
        RemoveBehaviour(5,3);
        return;
    }
    unsigned i = AddBehaviour(5,3);
    behaviours.At(i)->easeKind = easeKind;
    behaviours.At(i)->blendProgress = 0.0f;
    behaviours.At(i)->blendDuration = seconds;
    behaviours.At(i)->fromValue = fieldOfViewDegrees;
    behaviours.At(i)->toValue = fov;
}
