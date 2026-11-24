#include "ECBase/ECString.h"


class CCModule {
public:
    char pad0[0x36C];
    ECBase::ECString sharedChar2DAName;
    void SetSharedChar2DAName(ECBase::ECString name);
};

// FUNCTION: 0x006523D0
void CCModule::SetSharedChar2DAName(ECBase::ECString name)
{
    sharedChar2DAName = name;
}
