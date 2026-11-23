#include "ECBase/ECString.h"

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void LoadFromConfig(const ECBase::ECString& path);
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
    static void LoadKeyBindings();
};

// FUNCTION: 0x006EA8F0
void Input::LoadKeyBindings()
{
    if (s_actionsRegistered) {
        Eclipse::GroupedInputMappings::Get()->LoadFromConfig(g_ClientOptions->prefix + L"KeyBindings.ini");
    }
}
