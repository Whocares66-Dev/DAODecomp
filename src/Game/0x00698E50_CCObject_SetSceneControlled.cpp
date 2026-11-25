#include "SmartData/Attribute.h"
// Candidate for 0x00698E50 CCObject::SetSceneControlled.

#include "ECBase/ECDynArray.h"



class EffectsStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

// out of line in the exe: push_back 0x006F1340
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

class CCObject {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    int pad1[(0x70 - 0x14) / 4];
    EffectsStub fx;
    char pad2[0x23e - 0x74];
    unsigned char sceneControlled;
    void SetSceneControlled(unsigned int scene);
};

// the ids of the objects a scene controls (unnamed upstream)
extern ECBase::ECDynArray<unsigned int> DAT_00C33C6C;

// FUNCTION: 0x00698E50
void CCObject::SetSceneControlled(unsigned int scene)
{
    sceneControlled = (unsigned char)scene;
    if ((unsigned char)scene != 0 && fx.IsActive()) {
        scene = attr.Get();
        int idx = DAT_00C33C6C.IndexOf(scene);
        if (idx != -1) {
            return;
        }
        DAT_00C33C6C.push_back(scene);
        return;
    }
    scene = attr.Get();
    DAT_00C33C6C.RemoveValue(scene);
}
