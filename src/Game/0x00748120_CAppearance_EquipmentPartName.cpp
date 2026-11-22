#include "ECBase/ECString.h"

class CAppearance {
public:
    static void __stdcall EquipmentPartName(std::wstring* out, unsigned char part);
};

#pragma inline_depth(0)
// FUNCTION: 0x00748120
void __stdcall CAppearance::EquipmentPartName(std::wstring* out, unsigned char part)
{
    static unsigned char s_equipmentPartNames[7 * sizeof(std::wstring)];
    if (part < 7) {
        std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
        (out->*assign)(reinterpret_cast<std::wstring*>(s_equipmentPartNames)[part]);
        return;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
}
