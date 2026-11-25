#include "ECBase/ECString.h"
// Candidate for 0x00651A90 CCObject::SetEventScript.



#include "CCObject.h"

// FUNCTION: 0x00651A90
void CCObject::SetEventScript(void* name)
{
    eventScriptName = *(ECBase::ECString*)name;
    eventScriptSet = 1;
}
