// Candidate for 0x00699FE0 CCObject::ForScript_Engine_SetImmortal. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    char pad0[0x2C0];
    int immortal;
    void ForScript_Engine_SetImmortal(int param_1);
};

// FUNCTION: 0x00699FE0
void CCObject::ForScript_Engine_SetImmortal(int param_1)
{
    immortal = param_1;
}
