#include "ExitPartyPickerMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

}



class GameModePartyPicker {
public:
    char pad0[0xa0];
    bool showing;
    bool leaving;
    void ApplyPartyChanges();
    bool HandleMessage_ExitPartyPickerMessage(void* msg);
    bool HandleMessage_SubmitPartyChangesMessage(void* msg);
};

// FUNCTION: 0x00767060
bool GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage(void* msg)
{
    if (!showing && !leaving) {
        ApplyPartyChanges();
        ExitPartyPickerMessage msg;
        return HandleMessage_ExitPartyPickerMessage(&msg);
    }
    return true;
}
