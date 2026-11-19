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
    virtual void vf34();
    virtual void CloseScene(int sceneId);
    virtual void CloseSkills();
};
}

// FUNCTION: 0x00610970
void GUI::DragonAgeGUISystem::CloseSkills()
{
    CloseScene(0xd);
}
