#include <list>
#include "ClientAIMaster.h"
#include "SmartData/Attribute.h"



#pragma inline_depth(1)
// FUNCTION: 0x00649BE0
int ClientAIMaster::AddObject(void* object)
{
    int n = 0;
    if (object != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)object + 4);
        if (attr->Get() == -1) {
        } else {
            int id = attr->Get();
            objectIds.push_back(id);
            n = n + 1;
        }
    }
    return n;
}
