namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void unk0();
    virtual bool SetTheme(void* name, int delay);
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    // FUNCTION: 0x005B6D20
    bool SetTheme(void* name, int delay);
};

bool MusicThemeWrapper::SetTheme(void* name, int delay) {
    if (content != 0) {
        return content->SetTheme(name, delay);
    }
    return false;
}
