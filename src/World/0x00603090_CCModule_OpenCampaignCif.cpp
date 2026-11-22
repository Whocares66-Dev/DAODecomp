// Isolate the legacy ECString dependency supplied by Resources.h.
#define ECString ResourcesECString
#include "Resources.h"
#undef ECString
// Keep the standard-library typedef distinct from Resources.h's ABI string.
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring

extern int DAT_00AF0468;

class CCModule {
public:
    char pad0[0x46c];
    Resources res;
    void PreloadCifResources(const std::wstring& name);
    void OpenCampaignCif(const std::wstring& name);
};

// FUNCTION: 0x00603090
void CCModule::OpenCampaignCif(const std::wstring& name)
{
    std::wstring local2c(name);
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
