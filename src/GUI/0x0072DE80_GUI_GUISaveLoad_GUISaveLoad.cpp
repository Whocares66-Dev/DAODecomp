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
    virtual void* Clone() = 0;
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
}

class AttrA {
public:
    virtual void Dummy();
};

class AttrB {
public:
    virtual void Dummy2();
};

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public AttrA, public AttrB {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* message);
};

class GUISaveLoad : public GUIScene {
public:
    GUISaveLoad();
    virtual ~GUISaveLoad();
    virtual void Close();
};
}

// FUNCTION: 0x0072DE80
GUI::GUISaveLoad::GUISaveLoad() : GUIScene(L"SaveLoad", L"SaveLoad", 5, 0, 0)
{
}
