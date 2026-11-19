// Candidate for 0x007AD170 PartyTactics::HandleMessage_RefreshTacticsDataMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class PartyTactics {
public:
    void RefreshAllItems(bool flag);
    bool HandleMessage_RefreshTacticsDataMessage(void* message);
};

// FUNCTION: 0x007AD170
bool PartyTactics::HandleMessage_RefreshTacticsDataMessage(void* message)
{
    int* msg = (int*)message;
    RefreshAllItems(msg[1] != 0);
    return true;
}
