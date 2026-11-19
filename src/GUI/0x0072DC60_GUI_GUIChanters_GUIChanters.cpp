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
    virtual void GetClassInfo();
    virtual void Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace SmartData {
class AttrBase1 {
public:
    virtual void A0();
};
class AttrBase2 {
public:
    virtual void B0();
};
class SmartObject : public Messages::MessageObserver, public AttrBase1, public AttrBase2 {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    virtual void OnNotify(void* message);
};

class GUIChanters : public GUIScene {
public:
    GUIChanters();
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void* RegisterClass();
    virtual ~GUIChanters();
};
}

// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters()
    : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}
