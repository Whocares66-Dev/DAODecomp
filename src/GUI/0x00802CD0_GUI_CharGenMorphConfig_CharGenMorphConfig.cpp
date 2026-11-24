#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>


namespace GUI {
class CharGenMorphConfig {
public:
    CharGenMorphConfig();
    ~CharGenMorphConfig();
private:
    ECBase::ECDynArray<void*> ptrs0;
    ECBase::ECDynArray<ECBase::ECString> list10[6];
    ECBase::ECDynArray<ECBase::ECString> list70[6];
    ECBase::ECDynArray<void*> listD0[6];
    ECBase::ECDynArray<ECBase::ECString> list130[6];
    ECBase::ECDynArray<ECBase::ECString> v190;
    ECBase::ECDynArray<ECBase::ECString> v1A0;
    ECBase::ECDynArray<ECBase::ECString> v1B0;
    ECBase::ECDynArray<ECBase::ECString> v1C0;
    ECBase::ECDynArray<ECBase::ECString> v1D0;
    ECBase::ECDynArray<ECBase::ECString> v1E0;
    ECBase::ECDynArray<ECBase::ECString> v1F0;
    ECBase::ECDynArray<ECBase::ECString> v200;
    ECBase::ECDynArray<ECBase::ECString> v210;
    ECBase::ECDynArray<ECBase::ECString> v220;
    ECBase::ECDynArray<ECBase::ECString> v230;
};
}

// FUNCTION: 0x00802CD0
GUI::CharGenMorphConfig::CharGenMorphConfig()
{
}
