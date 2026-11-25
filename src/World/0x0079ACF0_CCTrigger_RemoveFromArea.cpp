#include "SmartData/Attribute.h"
// Candidate for 0x0079ACF0 CCTrigger::RemoveFromArea.



class Core {
public:
    int unk;
    template<class T> void VectorRemoveValue(T* value);
    template<class T> bool VectorContains(T* value);
};

class CCArea {
public:
    int pad0[0x1c0 / 4];
    Core triggerAndAreaOfEffectIds;
    int pad1[(0x338 - 0x1c4) / 4];
    Core trapIds;
};

class CCObject {
public:
    virtual ~CCObject();
    CCArea* Area();
    void RemoveFromArea();
};

class CCTrigger : public CCObject {
public:
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    void RemoveFromArea();
};

// FUNCTION: 0x0079ACF0
void CCTrigger::RemoveFromArea()
{
    CCArea* area = this->Area();
    if (area != 0) {
        void* id = attr.Get();
        area->triggerAndAreaOfEffectIds.VectorRemoveValue(&id);
        id = attr.Get();
        if (area->trapIds.VectorContains(&id) == true) {
            id = attr.Get();
            area->trapIds.VectorRemoveValue(&id);
        }
    }
    CCObject::RemoveFromArea();
}
