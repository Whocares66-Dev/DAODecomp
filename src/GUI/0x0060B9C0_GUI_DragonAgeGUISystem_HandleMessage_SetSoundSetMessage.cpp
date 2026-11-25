#include "SmartData/Attribute.h"
#include <typeinfo>

struct SoundSetMessage {
    int header;
    void* name;
};



class CCCreature {
public:
    void ForScript_SetSoundSet(void* name, int flag);
};

class AttrHolder {
public:
    int pad0[0x5c / 4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

namespace GUI {
class GUIScene {
public:
    virtual void vf0();
    int pad0[0x110 / 4 - 1];
};

class GUICharGen : public GUIScene {
public:
    AttrHolder* unk110;
};

class DragonAgeGUISystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual GUIScene* Scene(int sceneId);
    bool HandleMessage_SetSoundSetMessage(::SoundSetMessage* msg);
};
}

// FUNCTION: 0x0060B9C0
bool GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage(::SoundSetMessage* msg)
{
    GUICharGen* g = dynamic_cast<GUICharGen*>(Scene(1));
    if (g != 0) {
        CCCreature* c = (CCCreature*)g->unk110->attr.Get();
        if (c != 0) {
            c->ForScript_SetSoundSet(&msg->name, 0);
            return true;
        }
    }
    return false;
}
