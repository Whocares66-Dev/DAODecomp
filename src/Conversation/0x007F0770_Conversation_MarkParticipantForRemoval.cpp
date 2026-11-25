#include "Conversation.h"


// FUNCTION: 0x007F0770
void Conversation::MarkParticipantForRemoval(unsigned int objectId)
{
    void * p = FindParticipant(objectId);
    if (p != 0) {
        *((char*)p + 5) = 1;
    }
}
