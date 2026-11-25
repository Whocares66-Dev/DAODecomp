#include "SmartData/Attribute.h"
void* __cdecl GetControlledCreature();
// The original passes this in ecx and tail-jumps: a __fastcall free function with one argument in ecx.
void* __fastcall GetHeroCreature(void* self);

class GameModeDialog {
public:
    int pad0[0x170 / 4];
    unsigned int ownerId;
    void* GetCameraPartner();
};

// FUNCTION: 0x0068D270
void* GameModeDialog::GetCameraPartner()
{
    void* creature = GetControlledCreature();
    bool useHero = true;
    if (creature != 0) {
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = reinterpret_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>((char*)creature + 4);
        if (attr->Get() != ownerId) {
            useHero = false;
        }
    }
    if (useHero) {
        return GetHeroCreature(this);
    }
    return creature;
}
