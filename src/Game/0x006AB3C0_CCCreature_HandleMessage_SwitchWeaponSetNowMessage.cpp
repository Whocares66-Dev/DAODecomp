// Keep the message destructor out of line, while retaining the original
// inlined construction. These code-generation controls do not change its layout.
#pragma optimize("", off)
#define SwitchWeaponSetMessage(...) __forceinline SwitchWeaponSetMessage(__VA_ARGS__)
#include "SwitchWeaponSetMessage.h"
#undef SwitchWeaponSetMessage
#pragma optimize("", on)
#pragma inline_depth(2)

#include "CCCreature.h"


// FUNCTION: 0x006AB3C0
bool CCCreature::HandleMessage_SwitchWeaponSetNowMessage(int unused)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage_SwitchWeaponSetMessage(&msg);
}
