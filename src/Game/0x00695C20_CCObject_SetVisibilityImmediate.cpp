class CCObject {
public:
    int pad0[0x63];
    unsigned char visibilityState;
    unsigned char visibilityTarget;
    unsigned char pad1[0x16];
    bool fadeFlag;
    unsigned char pad2[0x23];
    int visibilityLock;
    float GetFadeTargetAlpha();
    void SetFade(float alpha, bool flag);
    void SetVisibilityImmediate(unsigned char visible);
};

// FUNCTION: 0x00695C20
void CCObject::SetVisibilityImmediate(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1) {
        visibilityState = visible;
        float alpha;
        if (visible == 1) {
            visibilityTarget = 1;
            alpha = GetFadeTargetAlpha();
        } else {
            visibilityTarget = 0;
            alpha = GetFadeTargetAlpha();
        }
        SetFade(alpha, fadeFlag);
    }
}
