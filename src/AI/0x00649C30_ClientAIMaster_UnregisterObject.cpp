#include "SmartData/Attribute.h"
class Core {
public:
    template<class T> void ListRemoveValue(const T* value);
};

class ClientAIMaster : public Core {
public:
    char pad0[0x1c];
    std::vector<unsigned int> deferredRemovals;
    char pad1[0x5c - 0x1c - 0x10];
    unsigned char walking;
    int UnregisterObject(void* object);
};

// FUNCTION: 0x00649C30
int ClientAIMaster::UnregisterObject(void* object)
{
    unsigned int id = (unsigned int)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)object + 4))->Get();
    if (walking != 0) {
        deferredRemovals.push_back(id);
        return 1;
    }
    ListRemoveValue<unsigned int>(&id);
    return 1;
}
