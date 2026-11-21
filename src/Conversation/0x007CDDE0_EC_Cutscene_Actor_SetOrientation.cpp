// Candidate for 0x007CDDE0 EC::Cutscene::Actor::SetOrientation. Check: python tools/daocheck.py <this file>

#include "Quaternion.h"  // verified class header (tools/adopt.py)
class CClientExoApp;
extern CClientExoApp* g_clientExoApp;



class SoundEmitter {
public:
    void SetFromRotation(void* quat);
};

class AnimBase {
public:
    bool SetOrientation(void* orientation);
};

namespace Graphics { class IBaseObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(void* orientation);
}; }

class ModelComp {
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
    virtual AnimBase* GetAnimBase();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetOrientation(void* quaternion, bool storeAlso);
    void* GetMappedCreature();

    char pad0[0xa0];
    Quaternion baseOrientation;
    char pad1[0xc0 - 0xb0];
    Quaternion orientation;
    char pad2[0x154 - 0xd0];
    Graphics::IBaseObject* model;
    char pad3[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad4[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
    char pad5[0x3f0 - 0x1e4];
    SoundEmitter soundEmitter;
};
}
}

// FUNCTION: 0x007CDDE0
void EC::Cutscene::Actor::SetOrientation(void* quaternion, bool storeAlso)
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature) {
                ModelComp* comp = (ModelComp*)((char*)creature + 0x70);
                comp->GetAnimBase()->SetOrientation(quaternion);
            }
        }
    } else {
        if (model != 0) {
            ((Graphics::IBaseObject* volatile&)model)->SetOrientation(quaternion);
        } else {
            AnimBase* anim = assembledEntity;
            if (anim) anim->SetOrientation(quaternion);
        }
    }
    soundEmitter.SetFromRotation(quaternion);
    if (storeAlso) {
        Quaternion* q = (Quaternion*)quaternion;
        baseOrientation.x = q->x;
        baseOrientation.y = q->y;
        baseOrientation.z = q->z;
        baseOrientation.w = q->w;
    }
    Quaternion* q2 = (Quaternion*)quaternion;
    orientation.x = q2->x;
    orientation.y = q2->y;
    orientation.z = q2->z;
    orientation.w = q2->w;
}



