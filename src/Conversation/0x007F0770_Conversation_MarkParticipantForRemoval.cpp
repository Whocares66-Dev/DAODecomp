class Conversation {
public:
    char pad0[0x0];
    void * FindParticipant(unsigned int participantId);
    void MarkParticipantForRemoval(unsigned int objectId);
};

// FUNCTION: 0x007F0770
void Conversation::MarkParticipantForRemoval(unsigned int objectId)
{
    void * p = FindParticipant(objectId);
    if (p != 0) {
        *((char*)p + 5) = 1;
    }
}
