#include "SmartData/Attribute.h"
class CCArea {
public:
    int pad0[0x8D];
    int loadedFromSave;
};

class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void* vf14();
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
    virtual unsigned int CreateVisual(void* row, int a, int b, int c, int d);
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
    virtual void vf6C();
    virtual void vf70();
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
    virtual struct CCArea* GetArea();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    unsigned char HasAnimationModel();
};

// FUNCTION: 0x00697830
unsigned int CCObject::CreateVisual(void* row, int a, int b, int c, int d)
{
    unsigned int result = a;
    CCObject* self = (CCObject*)((char*)this - 0x70);
    CCArea* area = self->GetArea();
    bool ok = self->HasAnimationModel() || self->vf14() != 0;
    if (area != 0 && area->loadedFromSave == 0 && ok) {
        ((unsigned int*)row)[1] = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this - 0x6c))->Get();
        result = VfxManager::Get()->Place(row, a, b, 0, 0, 0);
    }
    return result;
}
