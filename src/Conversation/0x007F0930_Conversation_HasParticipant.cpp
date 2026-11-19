// Candidate for 0x007F0930 Conversation::HasParticipant

class Conversation {
public:
    char pad0[0x94];
    unsigned char ending;
    void * FindParticipant(int participantId);
    bool HasParticipant(unsigned int objectId);
};

// FUNCTION: 0x007F0930
bool Conversation::HasParticipant(unsigned int objectId)
{
    if (ending != 0)
        return false;
    return FindParticipant(objectId) != 0;
}
