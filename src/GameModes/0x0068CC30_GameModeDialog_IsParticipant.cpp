// Candidate for 0x0068CC30 GameModeDialog::IsParticipant. Check: python tools/daocheck.py <this file>

class Conversation {
public:
    bool HasParticipant(unsigned int objectId);
};

class CutscenePlayer {
public:
    bool IsObjectBound(int objectId);
};

class GameModeDialog {
public:
    int pad0[0x1c8 / 4];
    Conversation* conversation;
    int pad1[(0x208 - 0x1cc) / 4];
    CutscenePlayer* lineCutscene;
    int pad2[(0x308 - 0x20c) / 4];
    bool leaving;
    bool IsParticipant(unsigned int creatureId);
};

// FUNCTION: 0x0068CC30
bool GameModeDialog::IsParticipant(unsigned int creatureId)
{
    if (!leaving) {
        if (conversation != 0) {
            return conversation->HasParticipant(creatureId);
        }
        if (lineCutscene != 0) {
            return lineCutscene->IsObjectBound(creatureId);
        }
    }
    return false;
}
