#include "ECBase/ECString.h"


class CCModule {
public:
    char pad0[0x350];
    ECBase::ECString sharedCharAreaName;
    void SetSharedCharAreaName(ECBase::ECString name);
};

// FUNCTION: 0x00652370
void CCModule::SetSharedCharAreaName(ECBase::ECString name)
{
    sharedCharAreaName = name;
}
