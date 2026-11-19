// Candidate for 0x005B6D40 MusicThemeWrapper::SetTrack. Check: python tools/daocheck.py <this file>

class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Slot2(void* track, bool flag, bool force);
    virtual void Slot3();
    virtual void NoOp();
};

class MusicThemeWrapper {
public:
    CMusicThemeContent* content;
    bool SetTrack(void* track, bool flag, bool force);
};

// FUNCTION: 0x005B6D40
bool MusicThemeWrapper::SetTrack(void* track, bool flag, bool force)
{
    if (this->content != 0)
    {
        return this->content->Slot2(track, flag, force);
    }
    return false;
}
