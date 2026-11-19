// Candidate for 0x006A8D10 CCCreature::CanBePushedAside.

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject {
public:
    int pad0[0x2d4 / 4];
    int unk2D4;                   // 0x2D4
    bool IsControlled();
    bool IsInCombat();
    bool InPartyByte();
    bool CanBePushedAside();
};

__declspec(noinline) bool CCCreature::InPartyByte() { return false; }

// FUNCTION: 0x006A8D10
bool CCCreature::CanBePushedAside()
{
    if (IsControlled() && IsInCombat())
        return false;
    if (InPartyByte())
    {
        int cmd = GetCurrentCommand();
        if (unk2D4 == 0)
        {
            if (cmd != 0 && *(unsigned char*)(cmd + 2) != 0x0e && *(unsigned char*)(cmd + 2) != 0x0d)
                return false;
            return true;
        }
    }
    return false;
}
