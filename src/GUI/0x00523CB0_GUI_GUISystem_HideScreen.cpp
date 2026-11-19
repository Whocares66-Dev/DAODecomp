namespace GUI {

class ScaleformManager {
public:
    void HideMovie(void* name);
};

class GUISystem {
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
    virtual int SceneIdByName(void* name);
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual int Scene(int key);
    int pad0[(0x120 - 4) / 4];
    ScaleformManager* scaleformManager;
    void HideScreen(void* name);
};

}

class Stub {
public:
    void* GetAddress_0xC();
};

// FUNCTION: 0x00523CB0
void GUI::GUISystem::HideScreen(void* name)
{
    int scene = Scene(SceneIdByName(name));
    if (scene != 0) {
        ScaleformManager* m = scaleformManager;
        if (m != 0) {
            Stub* s = (Stub*)(scene + 0x74);
            m->HideMovie(s->GetAddress_0xC());
        }
    }
}
