// Candidate for 0x007A2AE0 CSSubActionHandler::MoveBlockedByHoldPosition.

class EffectsHolder {
public:
    unsigned int GetEffectsFlags();
};

class Stub {
public:
    bool GetByte_0xC();
};

class CCParty {
public:
    char pad0[0xa4];
    Stub holdPositions;
};

class Command {
public:
    int pad0[4];
    int playerIssued;
    int RespectsHoldPosition();
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject {
public:
    CCParty *GetParty();
};

class CSSubActionHandler {
public:
    static bool __stdcall MoveBlockedByHoldPosition(void *creature);
};

// FUNCTION: 0x007A2AE0
bool __stdcall CSSubActionHandler::MoveBlockedByHoldPosition(void *creature)
{
    CCCreature *c = (CCCreature *)creature;
    unsigned int flags = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & 1) != 0) {
        return true;
    }
    if (c->GetCurrentCommand() != 0) {
        Command *cmd = (Command *)c->GetCurrentCommand();
        if (cmd->playerIssued == 0) {
            if (((Stub *)((char *)creature + 0x4f8))->GetByte_0xC()) {
                if (c->GetParty() != 0) {
                    if (c->GetParty()->holdPositions.GetByte_0xC()) {
                        if (cmd->RespectsHoldPosition()) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
