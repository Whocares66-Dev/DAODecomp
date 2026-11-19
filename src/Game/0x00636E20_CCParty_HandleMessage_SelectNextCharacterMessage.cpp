// Candidate for 0x00636E20 CCParty::HandleMessage_SelectNextCharacterMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    bool CycleSelection(int step);
    bool HandleMessage_SelectNextCharacterMessage(int message);
};

// FUNCTION: 0x00636E20
bool CCParty::HandleMessage_SelectNextCharacterMessage(int message)
{
    return CycleSelection(1);
}
