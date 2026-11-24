// Isolate the legacy ECString dependency supplied by Resources.h.
#include "Resources.h"
// Keep the standard-library typedef distinct from Resources.h's ABI string.
#include "ECBase/ECString.h"

extern int DAT_00AF0468;

class CCModule {
public:
    char pad0[0x46c];
    Resources res;
    void PreloadCifResources(const ECBase::ECString& name);
    void OpenCampaignCif(const ECBase::ECString& name);
};

// FUNCTION: 0x00603090
void CCModule::OpenCampaignCif(const ECBase::ECString& name)
{
    ECBase::ECString local2c(name);
    ((ECBase::ECString*)&local2c)->RemoveInvalidCharacters(true, false, false);
    local2c.append(L".cif");
    res = Resources::FindNoWait(&local2c, DAT_00AF0468);
    if (res.resource == 0) {
        ((ECBase::ECString*)&local2c)->Assign(L"campaign.cif");
        res.Release();
        res = Resources::FindNoWait(&local2c, DAT_00AF0468);
    }
    PreloadCifResources(name);
}
