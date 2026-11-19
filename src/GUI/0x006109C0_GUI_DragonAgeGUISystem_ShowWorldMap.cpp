// Candidate for 0x006109C0 GUI::DragonAgeGUISystem::ShowWorldMap. Check: python tools/daocheck.py <this file>

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void ShowScene(int sceneId);
    virtual void CloseScene(int sceneId);
    void ShowWorldMap();
};
}

// FUNCTION: 0x006109C0
void GUI::DragonAgeGUISystem::ShowWorldMap()
{
    ShowScene(0x10);
}
