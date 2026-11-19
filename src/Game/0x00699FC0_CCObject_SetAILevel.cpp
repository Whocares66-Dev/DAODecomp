// Candidate for 0x00699FC0 CCObject::SetAILevel. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    char pad0[0x2B0];
    int aiLevel;
    void SetAILevel(int level);
};

// FUNCTION: 0x00699FC0
void CCObject::SetAILevel(int level)
{
    aiLevel = level;
}
