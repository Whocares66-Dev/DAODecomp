#include "ECBase/ECString.h"
// Candidate for 0x00651A90 CCObject::SetEventScript.



class CCObject {
public:
    int pad0[0x9B];
    ECBase::ECString eventScriptName;
    unsigned char eventScriptSet;
    void SetEventScript(void* name);
};

// FUNCTION: 0x00651A90
void CCObject::SetEventScript(void* name)
{
    eventScriptName = *(ECBase::ECString*)name;
    eventScriptSet = 1;
}
