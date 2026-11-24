#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

class CCObject : public CGameObject {
public:
    int pad0[0x28];
    ECBase::ECString tagText;
    void GetDebugString(void* outName);
};

// FUNCTION: 0x00694D10
void CCObject::GetDebugString(void* outName)
{
    CGameObject::GetDebugString(outName);
    ECBase::ECString& out = *(ECBase::ECString*)outName;
    out = out + L" Tag:" + tagText;
}
