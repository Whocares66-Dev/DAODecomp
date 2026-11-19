namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual bool ReturnFalse();
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool GetReturnToMainOnEnd();
};

// FUNCTION: 0x005B6DB0
bool MusicThemeWrapper::GetReturnToMainOnEnd()
{
    if (content != 0)
        return content->ReturnFalse();
    return false;
}
