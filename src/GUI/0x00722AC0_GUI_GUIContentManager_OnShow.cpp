namespace GUI {
class ContentRefresher {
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
    virtual void Slot18();
    virtual void Slot19();
    virtual void RefreshData();
};
}

namespace GUI {
class GUIScene {
public:
    virtual void OnNotified(void* attribute);
    int pad0[6];                       // 0x04..0x1B
    GUI::ContentRefresher refresher;   // 0x1C
    void OnShow();
};
}

namespace GUI {
class GUIContentManager : public GUI::GUIScene {
public:
    void OnShow();
};
}

// FUNCTION: 0x00722AC0
void GUI::GUIContentManager::OnShow()
{
    refresher.RefreshData();
    GUIScene::OnShow();
}
