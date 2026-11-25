#include "ECBase/ECString.h"

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void SaveToConfig(const ECBase::ECString& path);
};
}

#include "CClientOptions.h"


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
        Eclipse::GroupedInputMappings::Get()->SaveToConfig(g_ClientOptions->str550 + L"KeyBindings.ini");
    }
}
