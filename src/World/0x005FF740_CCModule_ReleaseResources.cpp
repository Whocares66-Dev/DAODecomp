#include "Resources.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
void __cdecl _invalid_parameter_noinfo();
class Resource;


class CCModule {
public:
    char pad0[0x46C];
    Resources res;

    ECBase::ECDynArray<Resources> cifs;
    void ReleaseResources();
};

// FUNCTION: 0x005FF740
void CCModule::ReleaseResources()
{
    res.Release();
    for (unsigned i = 0; i < cifs.size(); ++i) {
        cifs[i].Release();
    }
}

