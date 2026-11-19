// Candidate for 0x007CD250 EC::Cutscene::Actor::FindConversationParticipant. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CutscenePlayer {
public:
    void* FindConversationParticipant(unsigned int id);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* FindConversationParticipant();

    int pad0[0x150 / 4];
    CutscenePlayer* player;
    int pad1[(0x1C0 - 0x154) / 4];
    unsigned int mappedCreatureId;
};
}
}

// FUNCTION: 0x007CD250
void* EC::Cutscene::Actor::FindConversationParticipant()
{
    return player->FindConversationParticipant(mappedCreatureId);
}
