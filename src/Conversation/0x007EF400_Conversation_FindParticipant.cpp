#include "ECBase/ECDynArray.h"

class Conversation {
public:
    struct Participant {
        unsigned int objectId;
        int pad[4];
    };
    char pad0[0x70];
    ECBase::ECDynArray<Participant> participants;
    void* FindParticipant(int participantId);
};

// FUNCTION: 0x007EF400
void* Conversation::FindParticipant(int participantId)
{
    for (unsigned int i = 0; i < participants.size(); ++i) {
        if (participants[i].objectId == (unsigned int)participantId)
            return &participants[i];
    }
    return 0;
}
