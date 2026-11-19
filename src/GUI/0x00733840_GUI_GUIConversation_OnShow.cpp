namespace GUI {
class GUISystem {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CloseScreen(void* screen);
};
}

namespace SmartData {
class FilenameAttribute {
public:
    int pad0[10];                 // 0x00..0x27
    void* GetAddress_0xC();
};
}

namespace GUI {
class GUIScene {
public:
    virtual void OnNotified(void* attribute);
    int pad0[0x1C];                        // 0x04..0x73
    SmartData::FilenameAttribute filename; // 0x74
    int pad1[7];                           // 0x9C..0xB7
    GUI::GUISystem* system;                // 0xB8
    void OnShow();
};
}

namespace GUI {
class GUIConversation : public GUI::GUIScene {
public:
    void OnShow();
};
}

// FUNCTION: 0x00733840
void GUI::GUIConversation::OnShow()
{
    GUISystem* sys = system;
    sys->CloseScreen(filename.GetAddress_0xC());
    GUIScene::OnShow();
}
