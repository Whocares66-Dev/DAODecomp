namespace ECMemory {
void __cdecl Free(void* p);
}

class StateAnimator {
public:
    virtual void vf00(int flags);
};

class CCAreaOfEffectObject {
public:
    int pad0[0x440 / 4];
    void* stateBuffer0;
    void* stateBuffer1;
    unsigned int* stateFlags;
    int pad1[(0x484 - 0x44c) / 4];
    void* stateBuffer2;
    int pad2[(0x48c - 0x488) / 4];
    unsigned short* stateAnimIds;
    StateAnimator* stateAnimator;
    void FreeStateBuffers();
};

// FUNCTION: 0x007E45E0
void CCAreaOfEffectObject::FreeStateBuffers()
{
    if (this->stateFlags != 0) {
        ECMemory::Free(this->stateFlags);
        this->stateFlags = 0;
    }
    if (this->stateAnimIds != 0) {
        ECMemory::Free(this->stateAnimIds);
        this->stateAnimIds = 0;
    }
    if (this->stateBuffer2 != 0) {
        ECMemory::Free(this->stateBuffer2);
        this->stateBuffer2 = 0;
    }
    if (this->stateBuffer1 != 0) {
        ECMemory::Free(this->stateBuffer1);
        this->stateBuffer1 = 0;
    }
    if (this->stateBuffer0 != 0) {
        ECMemory::Free(this->stateBuffer0);
        this->stateBuffer0 = 0;
    }
    if (this->stateAnimator != 0) {
        this->stateAnimator->vf00(1);
        this->stateAnimator = 0;
    }
}
