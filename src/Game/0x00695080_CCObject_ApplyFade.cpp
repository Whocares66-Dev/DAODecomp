// Candidate for 0x00695080 CCObject::ApplyFade.

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool SetOpacity(float a, unsigned int flag);
};

class CCObject {
public:
    int pad0[0x154 / 4];
    AnimBase* animBase;
    int pad1[(0x190 - 0x158) / 4];
    float fadeValue;
    float unk194;
    float fadeScale;
    float unk19C;
    int pad2;
    unsigned char fadeFlag;
    unsigned char unk1A5;
    bool ApplyFade(bool force);
};

// FUNCTION: 0x00695080
bool CCObject::ApplyFade(bool force)
{
    bool result = false;
    AnimBase* ab = animBase;
    if (ab != 0) {
        float a = fadeScale * fadeValue;
        if (force || a != 1.0f || fadeScale != unk19C ||
            (a == 1.0f && unk194 != 1.0f) || fadeFlag != unk1A5) {
            result = ab->SetOpacity(a, fadeFlag);
            unk194 = fadeValue;
            unk1A5 = fadeFlag;
            unk19C = fadeScale;
        }
    }
    return result;
}
