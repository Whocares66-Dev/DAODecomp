// Candidate for 0x00A55A70 GUI::GUIScene::OnNotified.

namespace GUI {
class GUISystem {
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
    virtual int SceneIdByName(void* name);
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void CacheScene(unsigned int id);
    virtual void UncacheScene(unsigned int id);
};
}

struct Stub {
    char GetByte_0xC();
};

namespace GUI {
class GUIScene {
public:
    void OnNotified(void* attribute);
    int pad0[0x50 / 4];
    int name[(0xA0 - 0x50) / 4];   // +0x50 std::wstring name (stand-in)
    int cached[4];                 // +0xA0 SmartData::Attribute<bool> cached
    GUISystem* system;             // +0xB0
};
}

// FUNCTION: 0x00A55A70
void GUI::GUIScene::OnNotified(void* attribute)
{
    if (attribute == cached) {
        GUISystem* pGVar1 = system;
        int id = pGVar1->SceneIdByName(name);
        char cVar2 = reinterpret_cast<Stub*>(cached)->GetByte_0xC();
        pGVar1 = system;
        if (cVar2 != 0) {
            pGVar1->CacheScene(id);
            return;
        }
        pGVar1->UncacheScene(id);
    }
}
