#include "ECBase/ECString.h"


class CCModule {
public:
    char pad0[0x350];
    ECBase::ECString sharedCharAreaName;
    void SetSharedCharAreaName(ECBase::ECString w0, int w1, int w2, int w3, int w4, int w5, int w6);
};

// FUNCTION: 0x00652370
void CCModule::SetSharedCharAreaName(ECBase::ECString w0, int w1, int w2, int w3, int w4, int w5, int w6)
{
    sharedCharAreaName = w0;
}
