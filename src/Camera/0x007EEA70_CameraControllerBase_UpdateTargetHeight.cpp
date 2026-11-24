#include "SmartData/Attribute.h"
#include <math.h>
#include <intrin.h>
#include "CGameObject.h"

namespace ECBase {
template<class T> class ECList {
public:
    bool Contains(const T& value);
    int unk0[4];
};
}

namespace Core {
template<class T> class ListQueue : public ECBase::ECList<T> {};
}

class CCCreature : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual float GetHeight(bool followed);
};

extern float DAT_00B24554;

class CameraRig;
class CameraControllerBase {
public:
    virtual ~CameraControllerBase();
    CameraRig* rig;
    unsigned int targetId;
    char pad0C[0x2C - 0x0C];
    float targetHeight;
    float field30;
    Core::ListQueue<unsigned int> followedObjects;

    static CCCreature* __stdcall FindCreature(unsigned int id);
    bool ReadCreatureHeight(unsigned int target, float& height);
    void UpdateTargetHeight(float dt);
};

__forceinline bool CameraControllerBase::ReadCreatureHeight(unsigned int target, float& height)
{
    CCCreature* creature = FindCreature(target);
    if (creature) {
        bool followed;
        {
            unsigned int id = creature->CGameObject_data.Get();
            _ReadWriteBarrier();
            followed = followedObjects.Contains(id);
        }
        height = creature->GetHeight(followed);
        return true;
    }
    return false;
}

// FUNCTION: 0x007EEA70
void CameraControllerBase::UpdateTargetHeight(float dt)
{
    static float s_targetHeightEaseSeconds = 0.15f;
    float height = 0.0f;
    ReadCreatureHeight(targetId, height);

    float distance = fabsf(height - targetHeight);
    float ease = DAT_00B24554 < s_targetHeightEaseSeconds ? s_targetHeightEaseSeconds : DAT_00B24554;
    float speed = distance / ease;
    if (distance < DAT_00B24554) {
        targetHeight = height;
        return;
    }
    dt = speed * dt < distance ? speed * dt : distance;
    if (height < targetHeight)
        dt = (float)(dt * -1.0);
    targetHeight = dt + targetHeight;
}
