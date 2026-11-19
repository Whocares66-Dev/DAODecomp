// Candidate for 0x005B6D10 MusicThemeWrapper::Restart. Check: python tools/daocheck.py <this file>

class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void NoOp();
};

class MusicThemeWrapper {
public:
    CMusicThemeContent* content;
    void Restart();
};

// FUNCTION: 0x005B6D10
void MusicThemeWrapper::Restart()
{
    if (this->content != 0)
    {
        this->content->NoOp();
    }
}
