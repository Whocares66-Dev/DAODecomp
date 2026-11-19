namespace SmartData {
template <class T> class Attribute {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C(); virtual void unk50();
    virtual void SetValue(T value);
    int unk[4];
};
}

namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); int a; };
class BaseB { public: virtual void OnNotified(void* attribute); int b[4]; };
class BaseC { public: virtual void fc(); };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
    void SetShowContents(bool show);
    bool HandleMessage_HideBookFrontMessage(void* message);
};
}

class GUISystem {
public:
    virtual void unk_vt00(); virtual void unk_vt01(); virtual void unk_vt02(); virtual void unk_vt03();
    virtual void unk_vt04(); virtual void unk_vt05(); virtual void unk_vt06(); virtual void unk_vt07();
    virtual void unk_vt08(); virtual void unk_vt09(); virtual void unk_vt10(); virtual void unk_vt11();
    virtual void unk_vt12(); virtual void unk_vt13();
    virtual void unk_vt14(int code);
};

class CClientExoApp {
public:
    int pad0[0x56];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00717100
bool GUI::GUIBookback::HandleMessage_HideBookFrontMessage(void* message)
{
    g_clientExoApp->guiSystem->unk_vt14(0x3c);
    return true;
}
