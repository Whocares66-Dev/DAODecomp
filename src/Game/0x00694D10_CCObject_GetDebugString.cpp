#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

#include "CCObject.h"

// FUNCTION: 0x00694D10
void CCObject::GetDebugString(void* outName)
{
    CGameObject::GetDebugString(outName);
    ECBase::ECString& out = *(ECBase::ECString*)outName;
    out = out + L" Tag:" + tagText;
}
