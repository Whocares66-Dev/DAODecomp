namespace GUI {

class GUIScene {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual void Slot4();
    virtual void OnShow();
    virtual void Close();
    char pad0[0xc0 - 4];
};

class PendingObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(int flags);
};

class GUICharacterRecord : public GUIScene {
public:
    PendingObject* unkC0;
    virtual void Close();
};

}

// FUNCTION: 0x0073BF30
void GUI::GUICharacterRecord::Close()
{
    PendingObject* p = unkC0;
    if (p != 0) {
        p->Release(1);
        unkC0 = 0;
    }
    GUIScene::Close();
}
