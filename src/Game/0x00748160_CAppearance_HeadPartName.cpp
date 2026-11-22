#include "ECBase/ECString.h"

class CAppearance {
public:
    static bool __stdcall HeadPartName(std::wstring* out, unsigned char part);
};

#pragma inline_depth(0)
// FUNCTION: 0x00748160
bool __stdcall CAppearance::HeadPartName(std::wstring* out, unsigned char part)
{
    static unsigned char s_headPartNames[6 * sizeof(std::wstring)];
    if (part < 6) {
        *reinterpret_cast<std::basic_string<unsigned short>*>(out) = reinterpret_cast<std::basic_string<unsigned short>*>(s_headPartNames)[part];
        return true;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
    return false;
}
