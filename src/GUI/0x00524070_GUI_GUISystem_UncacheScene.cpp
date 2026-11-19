// Candidate for 0x00524070 GUI::GUISystem::UncacheScene.

namespace Core {
template <class T>
class Vector {
public:
    int unk0[4];
    void VectorRemoveValue(void* value);
};
}

namespace GUI {

class ScaleformManager {
public:
    bool HasMovie(void* name);
    void RemoveMovie(void* name, bool alsoUnload);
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
    virtual void vf30();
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
    int pad0[0x68 / 4];
    Core::Vector<unsigned int> cachedSceneIds;
    bool guiVisible;
    char pad1[0x120 - 0x7c - 1];
    ScaleformManager* scaleformManager;
    void UncacheScene(unsigned int id);
};

class Stub {
public:
    void* GetAddress_0xC();
};

}

// FUNCTION: 0x00524070
void GUI::GUISystem::UncacheScene(unsigned int id)
{
    unsigned int key = id;
    if (key != 0xffffffff) {
        cachedSceneIds.VectorRemoveValue(&id);
        int scene = Scene(key);
        if (scene != 0) {
            ScaleformManager* m = scaleformManager;
            if (m != 0) {
                void* name = ((Stub*)(scene + 0x74))->GetAddress_0xC();
                if (!m->HasMovie(name)) {
                    scaleformManager->RemoveMovie(name, true);
                }
            }
        }
    }
}
