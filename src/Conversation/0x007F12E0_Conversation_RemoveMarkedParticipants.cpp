#include "ECBase/ECDynArray.h"
class Conversation {
public:
    struct Participant { unsigned int objectId; unsigned char unk4; unsigned char marked; char pad[14]; };
    char pad0[0x70];
    ECBase::ECDynArray<Participant> participants;
    bool ReleaseAllParticipants(bool onlyMarked);
    void RemoveMarkedParticipants();
};
// FUNCTION: 0x007F12E0
void Conversation::RemoveMarkedParticipants()
{
    ReleaseAllParticipants(true);
    unsigned i = 0;
    while (i < participants.size()) {
        if (participants[i].marked) {
            participants.RemoveAt(i);
            --i;
        }
        ++i;
    }
}
