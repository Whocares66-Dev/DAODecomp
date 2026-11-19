class Conversation {
public:
    void* FindParticipant(int participantId);
};

class CutscenePlayer {
public:
    int pad0[0x23C / 4];
    Conversation* conversation;

    void* FindConversationParticipant(unsigned int id);
};

// FUNCTION: 0x007CD120
void* CutscenePlayer::FindConversationParticipant(unsigned int id)
{
    if (conversation != 0) {
        return conversation->FindParticipant(id);
    }
    return 0;
}
