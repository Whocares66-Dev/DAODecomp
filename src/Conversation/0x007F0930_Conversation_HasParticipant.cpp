// Candidate for 0x007F0930 Conversation::HasParticipant

#include "Conversation.h"


// FUNCTION: 0x007F0930
bool Conversation::HasParticipant(unsigned int objectId)
{
    if (ending != 0)
        return false;
    return FindParticipant(objectId) != 0;
}
