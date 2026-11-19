// Candidate for 0x005B6DE0 MusicThemeWrapper::HasTrackEnded.

namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual bool ReturnFalse_2C();
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool HasTrackEnded();
};

// FUNCTION: 0x005B6DE0
bool MusicThemeWrapper::HasTrackEnded()
{
    if (content != 0)
        return content->ReturnFalse_2C();
    return false;
}
