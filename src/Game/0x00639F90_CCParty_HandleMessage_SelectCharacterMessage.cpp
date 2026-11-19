// Candidate for 0x00639F90 CCParty::HandleMessage_SelectCharacterMessage. Check: python tools/daocheck.py <this file>

struct CharacterSelectMessage {
    int unk0;
    unsigned int characterId;
};

class CCParty {
public:
    void Select(unsigned int id, bool add);
    bool HandleMessage_SelectCharacterMessage(CharacterSelectMessage* message);
};

// FUNCTION: 0x00639F90
bool CCParty::HandleMessage_SelectCharacterMessage(CharacterSelectMessage* message)
{
    this->Select(message->characterId, false);
    return true;
}
