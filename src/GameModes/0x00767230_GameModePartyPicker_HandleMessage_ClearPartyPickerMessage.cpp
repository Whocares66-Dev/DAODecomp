#include "UnselectPartyMemberMessage.h"

class GameModePartyPicker {
public:
    bool HandleMessage_UnselectPartyMemberMessage(Messages::Message* msg);
    bool HandleMessage_ClearPartyPickerMessage(void* msg);
};

// FUNCTION: 0x00767230
bool GameModePartyPicker::HandleMessage_ClearPartyPickerMessage(void* msg)
{
    unsigned char i = 0;
    do {
        {
            UnselectPartyMemberMessage m;
            m.field4 = i;
            HandleMessage_UnselectPartyMemberMessage(&m);
        }
        i = i + 1;
    } while (i < 4);
    return true;
}
