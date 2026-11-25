#include "CCObject.h"
#include "Stub.h"

// FUNCTION: 0x00695620
void CCObject::DebugTraceByTag(int a, const ECBase::ECString& tag, const ECBase::ECString& c)
{
    bool bVar1 = tagText.operator==(tag);
    if (bVar1) {
        Stub::ReturnFalse();
    }
}