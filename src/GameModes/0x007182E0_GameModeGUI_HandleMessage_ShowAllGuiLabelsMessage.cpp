namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    char pad0[0x1c];
    __forceinline ECString(const long& value) { FromLong(value, 0); }
    __forceinline ~ECString() { ((std::wstring*)this)->~wstring(); }
    ECString& FromLong(long value, const wchar_t* format);
};
}

class IGUISystem {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void NoOp_12_58(int id, const std::wstring& name, const ECBase::ECString* text);
};

class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

struct ShowAllGuiLabelsMessage {
    virtual void* GetType();
    long unk4;
};

class GameModeGUI {
public:
    bool HandleMessage_ShowAllGuiLabelsMessage(const ShowAllGuiLabelsMessage& msg);
};

// FUNCTION: 0x007182E0
bool GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage(const ShowAllGuiLabelsMessage& msg)
{
    ECBase::ECString text(msg.unk4);
    std::wstring name(L"Map.ShowAllLabels");
    g_clientExoApp->guiSystem->NoOp_12_58(0xf, name, &text);
    return true;
}
