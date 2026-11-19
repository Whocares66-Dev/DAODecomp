// Candidate for 0x005B6E10 MusicThemeWrapper::GetCurrentTrackName.

class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool GetCurrentTrackName(void* outName);
};

class MusicThemeWrapper {
public:
    CMusicThemeContent* content;
    bool GetCurrentTrackName(void* outName);
};

// FUNCTION: 0x005B6E10
bool MusicThemeWrapper::GetCurrentTrackName(void* outName)
{
    if (this->content != 0)
    {
        return this->content->GetCurrentTrackName(outName);
    }
    return false;
}
