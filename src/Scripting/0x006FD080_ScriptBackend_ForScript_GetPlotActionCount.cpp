#include "SmartData/Attribute.h"
class ArmyControl {
public:
    static void* __stdcall FindArmyInfoById(unsigned int id);
};

class ScriptBackend {
public:
    static int __stdcall ForScript_GetPlotActionCount(unsigned int id);
};

// FUNCTION: 0x006FD080
int __stdcall ScriptBackend::ForScript_GetPlotActionCount(unsigned int id)
{
    int result = 0;
    void* info = ArmyControl::FindArmyInfoById(id);
    if (info != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)info + 0x7c);
        result = attr->Get();
    }
    return result;
}
