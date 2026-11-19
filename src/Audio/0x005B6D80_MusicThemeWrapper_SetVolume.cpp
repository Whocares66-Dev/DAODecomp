namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void unk0();
    virtual bool SetTheme(void* name, int delay);
    virtual void unk2();
    virtual void unk3();
    virtual void NoOp();
    virtual void unk5();
    virtual void SetVolume(float volume);
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    void SetVolume(float volume);
};

// FUNCTION: 0x005B6D80
void MusicThemeWrapper::SetVolume(float volume)
{
    if (content != 0) {
        content->SetVolume(volume);
    }
}
