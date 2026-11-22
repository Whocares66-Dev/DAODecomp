// Keep the message destructor out of line, while retaining the original
// inlined construction. These code-generation controls do not change its layout.
#pragma optimize("", off)
#define SwitchWeaponSetMessage(...) __forceinline SwitchWeaponSetMessage(__VA_ARGS__)
#include "SwitchWeaponSetMessage.h"
#undef SwitchWeaponSetMessage
#pragma optimize("", on)
#pragma inline_depth(2)

class CCCreature {
public:
    int pad0[0xD20 / 4];
    bool HandleMessage_SwitchWeaponSetMessage(Messages::Message* msg);
    bool HandleMessage_SwitchWeaponSetNowMessage(int unused);
};

// FUNCTION: 0x006AB3C0
bool CCCreature::HandleMessage_SwitchWeaponSetNowMessage(int unused)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage_SwitchWeaponSetMessage(&msg);
}
