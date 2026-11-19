namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void NoOp();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool SetState(float state);
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    bool SetMusicState(float state);
};

// FUNCTION: 0x005B6DF0
bool MusicThemeWrapper::SetMusicState(float state)
{
    if (content != 0)
    {
        return content->SetState(state);
    }
    return false;
}
