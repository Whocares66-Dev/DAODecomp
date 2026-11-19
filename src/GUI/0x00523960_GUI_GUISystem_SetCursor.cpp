namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

class SomeGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(void* arg);
};

class EclipseGame {
public:
    char pad0[0xc8];
    SomeGameObject* gameObject;
    static EclipseGame* Get();
};

extern unsigned short DAT_00adef14;

namespace GUI {

class GUISystem {
public:
    int pad0[0x104 / 4];
    int unk104;
    void SetCursor(ECBase::ECString* name);
};

}

// FUNCTION: 0x00523960
void GUI::GUISystem::SetCursor(ECBase::ECString* name)
{
    if (name->operator==(&DAT_00adef14)) {
        EclipseGame* game = EclipseGame::Get();
        game->gameObject->vf3C(&unk104);
        return;
    }
    EclipseGame* game = EclipseGame::Get();
    game->gameObject->vf3C(name);
}
