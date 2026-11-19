class ProgressTracker {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    int* GetAddress_0xC();
};

class ContentManager {
public:
    int pad0[0x68 / 4];
    ProgressTracker progress;
    void MarkProgressDirty();
};

// FUNCTION: 0x004AA960
void ContentManager::MarkProgressDirty()
{
    int* p = progress.GetAddress_0xC();
    *p = *p + 1;
    progress.unk9();
}
