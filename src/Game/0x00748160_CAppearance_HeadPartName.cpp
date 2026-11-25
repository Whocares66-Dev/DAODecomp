#include "ECBase/ECString.h"

class CAppearance {
public:
    static bool __stdcall HeadPartName(ECBase::ECString* out, unsigned char part);
};

#pragma inline_depth(0)
// FUNCTION: 0x00748160
bool __stdcall CAppearance::HeadPartName(ECBase::ECString* out, unsigned char part)
{
    static unsigned char s_headPartNames[6 * sizeof(ECBase::ECString)];
    if (part < 6) {
        *out = reinterpret_cast<ECBase::ECString*>(s_headPartNames)[part];
        return true;
    }
    out->Assign("");
    return false;
}
