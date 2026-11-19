// Candidate for 0x00699FF0 CCObject::ForScript_SetGroupId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    char pad0[0x3C0];
    int groupId;
    void ForScript_SetGroupId(int param_1);
};

// FUNCTION: 0x00699FF0
void CCObject::ForScript_SetGroupId(int param_1)
{
    groupId = param_1;
}
