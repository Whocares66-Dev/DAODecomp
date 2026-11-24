#include "ECBase/ECString.h"


namespace GUI {
class CharGenMorphConfig {
public:
    CharGenMorphConfig();
    ~CharGenMorphConfig();
    bool Load( const ECBase::ECString& resourceName);
    static void* Get();
};
}

// FUNCTION: 0x008042D0
void* __cdecl GUI::CharGenMorphConfig::Get()
{
    static bool s_loaded = false;
    static GUI::CharGenMorphConfig s_instance;
    if (!s_loaded) {
        {
            s_instance.Load(L"CharGenMorphCfg.xml");
        }
        s_loaded = true;
    }
    return &s_instance;
}
