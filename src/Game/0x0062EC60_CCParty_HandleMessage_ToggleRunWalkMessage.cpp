// Candidate for 0x0062EC60 CCParty::HandleMessage_ToggleRunWalkMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    int pad0[0x4a8 / 4];
    bool runWalk;
    bool HandleMessage_ToggleRunWalkMessage(void* message);
};

// FUNCTION: 0x0062EC60
bool CCParty::HandleMessage_ToggleRunWalkMessage(void* message)
{
    this->runWalk = (this->runWalk == false);
    return true;
}
