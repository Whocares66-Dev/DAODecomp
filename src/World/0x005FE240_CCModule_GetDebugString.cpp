#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CCModule : public CGameObject {
public:
    char pad0[0x218];
    ECBase::ECString resRef;
    void GetDebugString(void* out);
};

// FUNCTION: 0x005FE240
void CCModule::GetDebugString(void* out)
{
    CGameObject::GetDebugString(out);
    *(ECBase::ECString*)out = ((ECBase::ECString*)out)->operator+(L" ResRef:") + resRef;
}
