#include <vector>
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "SavePresetMessage.h"  // verified class header (tools/adopt.py)
struct PartyTacticEntry;

extern "C" void __cdecl _invalid_parameter_noinfo();



#include "Stub.h"




// FUNCTION: 0x007AE780
bool PartyTactics::HandleMessage_SavePresetMessage(void* message)
{
    ECBase::ECDynArray<PartyTacticEntry*>* src;
    SavePresetMessage* m = (SavePresetMessage*)message;
    int index = m->field4;
    if (index >= 0) {
        if (index < (int)customPresets.size()) {
            src = &customPresets[index];
            CopyEntryValues(src, tacticsList.GetValueAddress());
            int* pi = (int*)presetIndex.GetValueAddress();
            *pi = m->field4;
            int* pt = (int*)presetType.GetValueAddress();
            *pt = 1;
            unsigned char* pd = (unsigned char*)dirty.GetValueAddress();
            *pd = 0;
            dirty.NotifyObservers();
            presetType.NotifyObservers();
            presetIndex.NotifyObservers();
        }
    }
    return true;
}

