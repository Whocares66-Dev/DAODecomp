namespace std {
class wstring {
public:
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
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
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

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
    int pad[0x0a];
};

class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class Map, class Lookup, class Storage, class Notify> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int>>, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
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
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    int pad0[0x74 / 4];
};
}

namespace GUI {
class GUITactics : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    GUITactics();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUITactics();
    virtual void OnShow();
    virtual void Close();
    unsigned int showCount;
};
}

// FUNCTION: 0x0072DA00
GUI::GUITactics::GUITactics()
    : GUIScene(L"Tactics", L"Tactics", 3, 8, 0)
{
    showCount = 0;
}
