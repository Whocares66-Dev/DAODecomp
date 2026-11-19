class CCAreaOfEffectObject {
public:
    int pad0[0x448 / 4];
    unsigned int* stateFlags;
    int pad1[(0x464 - 0x44c) / 4];
    int stateCount;
    int pad2[(0x48c - 0x468) / 4];
    unsigned short* stateAnimIds;
    void* stateAnimator;
    int stateAnimatorReady;
    int SetStateAnimation(unsigned short state, unsigned char index);
    void AIUpdate(float arg);
};

// FUNCTION: 0x007E4780
void CCAreaOfEffectObject::AIUpdate(float arg)
{
    unsigned char index = 0;
    if (0 < this->stateCount) {
        unsigned int i = 0;
        do {
            if (this->stateFlags[i] > 0) {
                this->stateFlags[i] = 0;
                if (this->stateAnimIds[i] == 1) {
                    this->SetStateAnimation(2, index);
                }
            }
            index = index + 1;
            i = index;
        } while ((int)i < this->stateCount);
    }
    if (this->stateAnimator != 0 && this->stateAnimatorReady == 0) {
        this->stateAnimatorReady = 1;
    }
}
