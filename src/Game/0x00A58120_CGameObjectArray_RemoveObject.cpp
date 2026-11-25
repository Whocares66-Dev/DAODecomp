#include "WorldDatabase.h"
#include "SmartData/Attribute.h"
#include "Stub.h"

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* GetAttribute();
};


class CGameObjectArray {
public:
    bool RemoveObject(unsigned int id, unsigned int *out);
};

// FUNCTION: 0x00A58120
bool CGameObjectArray::RemoveObject(unsigned int id, unsigned int *out)
{
    *out = 0;
    GameObject* obj = (GameObject *)(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = obj->GetAttribute();
        if (attr != 0) {
            *out = attr->Get();
            reinterpret_cast<Stub*>(attr)->SetDword_0xC(0);
        }
        WorldDatabase::Get()->ReleaseObjectPtr((unsigned int*)&obj);
    }
    WorldDatabase::Get()->ReleaseObjectById(id);
    return false;
}
