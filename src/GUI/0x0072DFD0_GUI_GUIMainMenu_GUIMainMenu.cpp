namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int pad0[4];
};
}

namespace SmartData {
class AttrBase {
public:
    virtual ~AttrBase() {}
};

class AttrBase2 {
public:
    virtual ~AttrBase2() {}
};
}

namespace GUI {

class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::AttrBase, public SmartData::AttrBase2 {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void OnNotify(void* message);
    virtual void Close();
    virtual void Hide();
    virtual ~GUIScene();
    int pad[0x26];
};

class GUIMainMenu : public GUIScene {
public:
    GUIMainMenu();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMainMenu();
    virtual void OnShow();
};

}

// FUNCTION: 0x0072DFD0
GUI::GUIMainMenu::GUIMainMenu()
    : GUIScene(L"MainMenu", L"MainMenu", 5, 0, 0x20)
{
}
