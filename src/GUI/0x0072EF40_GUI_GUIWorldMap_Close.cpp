namespace GUI {
class GUIBookback {
public:
    void SetShowBlack(bool show);
};

class GUIScene {
public:
    void Close();
};

class GUISystem {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual GUIBookback* FindBookback(int id);
};

class GUIWorldMap : public GUIScene {
public:
    void Close();
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0072EF40
void GUI::GUIWorldMap::Close()
{
    GUIScene::Close();
    GUIBookback* bb = g_clientExoApp->guiSystem->FindBookback(0x3b);
    if (bb != 0) {
        bb->SetShowBlack(false);
    }
}
