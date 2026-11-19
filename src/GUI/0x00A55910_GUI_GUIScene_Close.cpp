// Candidate for 0x00A55910 GUI::GUIScene::Close.

namespace ECBase {
struct ECString {
    int pad[1];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    ~Attribute();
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
    int pad[1];
};

class Observer {
public:
    virtual void OnNotified(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};

}

namespace SmartData {
class AttributeHashBase {
public:
    virtual void* GetOwner();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public AttributeHashBase, public AttributeHashInner {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

namespace std {
struct wstring {
    int pad0[5];
    unsigned int size;
    int pad1;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
};
}

extern void* g_graphics;

struct ClientExoApp {
    char pad[0x158];
    void* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

// FUNCTION: 0x00A55910
void GUI::GUIScene::Close()
{
    if (name.size != 0) {
        if ((behaviourMask & 1) != 0) {
            void** gvt = *(void***)g_graphics;
            ((void (__thiscall*)(void*, int))gvt[0x98 / 4])(g_graphics, 1);
        }
        if ((behaviourMask & 4) != 0) {
            void** svt = *(void***)system;
            ((void (__thiscall*)(void*, std::wstring*))svt[0x144 / 4])(system, &name);
        }
        else {
            void** svt = *(void***)system;
            ((void (__thiscall*)(void*, std::wstring*))svt[0x48 / 4])(system, &name);
        }
        shown = false;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0) {
            ClientExoApp* app = g_clientExoApp;
            void* gs = app->guiSystem;
            void** vt = *(void***)gs;
            ((void (__thiscall*)(void*, int))vt[0x64 / 4])(gs, 0);
        }
    }
}
