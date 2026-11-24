#include "ECBase/ECDynArray.h"
class Conversation {
public:
    struct Participant {
        unsigned int objectId;
        int pad[4];
    };
    char pad0[0x70];
    ECBase::ECDynArray<Participant> participants;
    bool ReleaseParticipant(unsigned int objectId);
    void RemoveParticipant(unsigned int creatureId);
};

// FUNCTION: 0x007F1370
void Conversation::RemoveParticipant(unsigned int creatureId)
{
    ReleaseParticipant(creatureId);
    for (unsigned int i = 0; i < participants.size(); ++i) {
        if (participants[i].objectId == creatureId)
            participants.RemoveAt(i);
    }
}
