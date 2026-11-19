class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void NoOp();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool ReturnFalse(bool arg);
};

class MusicThemeWrapper {
public:
    CMusicThemeContent* content;
    bool IsPlaying(bool arg);
};

// FUNCTION: 0x005B6DC0
bool MusicThemeWrapper::IsPlaying(bool arg)
{
    if (this->content != 0)
    {
        return this->content->ReturnFalse(arg);
    }
    return false;
}
