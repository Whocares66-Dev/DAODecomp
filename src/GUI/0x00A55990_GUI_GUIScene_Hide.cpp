namespace std {
template<class T>
struct vector {
};
}

namespace SmartData {
class SmartObject {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[(0x28 - 0x4) / 4];
};
}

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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void HideScreen(void* name);
};
}

class GraphicsDevice {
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void SetSceneVisible(int on);
};

extern GraphicsDevice* g_graphics;

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotified(void* attribute);
    int pad1[(0x58 - 0x28) / 4];
    int nameBase[(0x6C - 0x58) / 4];  // +0x58 std::wstring name
    int nameSize;            // +0x6c
    int pad2[(0xA0 - 0x70) / 4];
    unsigned int behaviourMask;  // +0xa0
    int pad3[(0xB8 - 0xA4) / 4];
    GUI::GUISystem* system;       // +0xb8
    bool shown;              // +0xbc
    bool hiddenKept;         // +0xbd
};
}

// FUNCTION: 0x00A55990
void GUI::GUIScene::Hide()
{
    if (nameSize != 0) {
        if (behaviourMask & 1) {
            g_graphics->SetSceneVisible(1);
        }
        GUISystem* sys = system;
        sys->HideScreen((void*)nameBase);
        shown = false;
        hiddenKept = true;
    }
}
