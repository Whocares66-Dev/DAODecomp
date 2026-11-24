#include "ECBase/ECString.h"


class CCCreature {
public:
    int pad0[0x988 / 4];
    ECBase::ECString soundSetName;  // 0x988
    void ForScript_SetSoundSet(ECBase::ECString* name, int flag);
    bool HandleMessage_SetSoundSetMessage(struct SoundSetMessage* msg);
};

struct SoundSetMessage {
    int header;
    ECBase::ECString name;  // +4
};

// FUNCTION: 0x006BE480
bool CCCreature::HandleMessage_SetSoundSetMessage(SoundSetMessage* msg)
{
    ForScript_SetSoundSet(&msg->name, 0);
    soundSetName = msg->name;
    return true;
}
