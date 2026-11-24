#include "ECBase/ECString.h"

class CAppearance {
public:
    static void __stdcall EquipmentPartName(ECBase::ECString* out, unsigned char part);
};

#pragma inline_depth(0)
// FUNCTION: 0x00748120
void __stdcall CAppearance::EquipmentPartName(ECBase::ECString* out, unsigned char part)
{
    static unsigned char s_equipmentPartNames[7 * sizeof(ECBase::ECString)];
    if (part < 7) {
        ECBase::ECString& (ECBase::ECString::*assign)(const ECBase::ECString&) = &ECBase::ECString::operator=;
        (out->*assign)(reinterpret_cast<ECBase::ECString*>(s_equipmentPartNames)[part]);
        return;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
}
