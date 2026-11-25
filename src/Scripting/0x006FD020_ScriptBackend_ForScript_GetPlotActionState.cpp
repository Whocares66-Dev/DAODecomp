#include "SmartData/Attribute.h"
// Candidate for 0x006FD020 ScriptBackend::ForScript_GetPlotActionState. Check: python tools/daocheck.py <this file>



class ArmyControl {
public:
    void * FindArmyInfoById(unsigned int id);
};

class ScriptBackend {
public:
    unsigned int ForScript_GetPlotActionState(unsigned int id);
};

// FUNCTION: 0x006FD020
unsigned int ScriptBackend::ForScript_GetPlotActionState(unsigned int id)
{
    unsigned int result = 0;
    void * info = reinterpret_cast<ArmyControl*>(this)->FindArmyInfoById(id);
    if (info != 0) {
        result = reinterpret_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>((char*)info + 0x6c)->Get();
    }
    return result;
}
