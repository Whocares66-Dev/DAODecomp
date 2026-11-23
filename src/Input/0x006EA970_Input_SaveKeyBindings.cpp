#include "ECBase/ECString.h"

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void SaveToConfig(const ECBase::ECString& path);
};
}

class CClientOptions {
public:
    char pad0[0x550];
    ECBase::ECString prefix;
};

extern CClientOptions* g_ClientOptions;

class Input {
public:
    static bool s_actionsRegistered;
    static void SaveKeyBindings();
};

// FUNCTION: 0x006EA970
void Input::SaveKeyBindings()
{
    if (s_actionsRegistered) {
        Eclipse::GroupedInputMappings::Get()->SaveToConfig(g_ClientOptions->prefix + L"KeyBindings.ini");
    }
}
