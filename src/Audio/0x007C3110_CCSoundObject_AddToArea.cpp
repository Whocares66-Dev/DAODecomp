#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"



namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

class CCObject {
public:
    void SetLocation(void* area, void* pos, int flag);
};

class CCSoundObject : public CCObject {
public:
    void SetAddToAreaFlag(bool flag);
    char pad0[0x4A4];
    unsigned char field_0x4a4;
    void AddToArea(void* area);
};

// FUNCTION: 0x007C3110
void CCSoundObject::AddToArea(void* area)
{
    CCObject::SetLocation(area, &pad0[0x120], 0);
    unsigned int id = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get();
    ECBase::ECDynArray<unsigned int>* list = (ECBase::ECDynArray<unsigned int>*)((char*)area + 0x404);
    if (list->IndexOf(id) == -1) {
        list->push_back(id);
    }
    if (field_0x4a4 != 0) {
        SetAddToAreaFlag(true);
    }
}
