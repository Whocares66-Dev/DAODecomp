namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(float dt, int mode);
    virtual void NoOp();
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    void Update(float dt, int mode);
};

// FUNCTION: 0x005B6D60
void MusicThemeWrapper::Update(float dt, int mode)
{
    if (this->content != 0)
    {
        this->content->Slot3(dt, mode);
    }
}
