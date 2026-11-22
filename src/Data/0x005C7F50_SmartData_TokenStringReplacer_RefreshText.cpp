#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace SmartData {
extern int g_nullAttribute;

class TokenStringReplacer {
public:
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* a);

    int pad0[11];
    unsigned short unk30;
    unsigned char unk32;
    unsigned char pad33;
    IAttribute* finalAttribute;
    int pad38[3];
    ECBase::ECString text44;

    void RefreshText();
};
}

// FUNCTION: 0x005C7F50
void SmartData::TokenStringReplacer::RefreshText()
{
    if (finalAttribute != 0 && finalAttribute != (IAttribute*)&g_nullAttribute) {
        finalAttribute->GetTextInto(&text44);
        OnTokenChanged(&text44);
        return;
    }
    text44.Assign(L"");
    OnTokenChanged(&text44);
}
