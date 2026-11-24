#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;          // +0x58
    unsigned short originalAppearanceType;  // +0x5A

    unsigned int GetModelKind(unsigned char original);
};

// FUNCTION: 0x007490D0
unsigned int CAppearance::GetModelKind(unsigned char original)
{
    unsigned int type = appearanceType;
    unsigned int kind = 0;
    if (original != 0) {
        type = originalAppearanceType;
    }
    if (type == 0) {
        kind = 1;
    } else {
        ECBase::ECString name;
        if (g_rules->GetString(2, type, 0x5d092182, &name)) {
            unsigned short c = *name.ToLowerAscii().c_str();
            switch (c) {
            case 0x73: kind = 1; break;
            case 0x77: kind = 2; break;
            case 0x68: kind = 4; break;
            case 0x70: kind = 8; break;
            }
        }
    }
    return kind;
}
