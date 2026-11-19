// Candidate for 0x006951D0 CCObject::ResetFade.

class CCObject {
public:
    int pad0[0x63];
    unsigned char visibilityState;
    unsigned char visibilityTarget;
    static void __stdcall SetFade(float alpha, bool flag);
    static bool __stdcall ApplyFade(bool force);
    void ResetFade();
};

// FUNCTION: 0x006951D0
void CCObject::ResetFade()
{
    visibilityState = 1;
    visibilityTarget = 1;
    SetFade(1.0f, false);
    ApplyFade(false);
}
