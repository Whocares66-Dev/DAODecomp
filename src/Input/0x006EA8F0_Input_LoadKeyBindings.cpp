#include "ECBase/ECString.h"

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void LoadFromConfig(const ECBase::ECString& path);
};
}

#include "CClientOptions.h"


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
        Eclipse::GroupedInputMappings::Get()->LoadFromConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}
