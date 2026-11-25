#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();



class EffectGUIInfo {
public:
    int pad0[0x58 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk58;
};





// FUNCTION: 0x006AD2A0
EffectGUIInfo* __cdecl FindInListByAttribute0x58(
    int id, ECBase::ECDynArray<EffectGUIInfo*>* list)
{
    for (unsigned i = 0; i < list->size(); ++i) {
        if ((*list)[i]->unk58.Get() == id)
            return (*list)[i];
    }
    return 0;
}
