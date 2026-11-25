#include "SmartData/Attribute.h"
class VfxManager {
public:
    void* Find(unsigned int id);
    void* CreateEffect(void* a, int b, int c, int d, int e);
    int Place(void* a, int id, int b, int c, int d, int e);
};

// FUNCTION: 0x0079EDC0
int VfxManager::Place(void* a, int id, int b, int c, int d, int e)
{
    if (Find(id) != 0) {
        return id;
    }
    void* effect = CreateEffect(a, b, c, d, e);
    if (effect != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)effect + 4);
        return attr->Get();
    }
    return -1;
}
