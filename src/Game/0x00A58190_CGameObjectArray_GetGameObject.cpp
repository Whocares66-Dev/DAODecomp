#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
class SmartObject;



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

class WorldDatabase {
public:
    static WorldDatabase* Get();
    GameObject* FindObject(unsigned int id, bool take);
    void ReleaseObjectPtr(unsigned int* slot);
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

// FUNCTION: 0x00A58190
bool CGameObjectArray::GetGameObject(unsigned int id, int* out)
{
    *out = 0;
    GameObject* obj = WorldDatabase::Get()->FindObject(id, true);
    if (obj != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = obj->GetAttribute();
        if (attr != 0) {
            *out = attr->Get();
        }
        WorldDatabase::Get()->ReleaseObjectPtr((unsigned int*)&obj);
    }
    bool ok = (*out == 0);
    return ok;
}
