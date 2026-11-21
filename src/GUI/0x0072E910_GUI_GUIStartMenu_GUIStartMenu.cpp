
namespace ECBase { class ECString { public: int unk0; }; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace std {
class wstring {
public:
    int unk0;
    int storage[4];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const std::wstring& value);
    Attribute(const Attribute& other);
    ~Attribute();
};

class TokenRegistrar {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(std::wstring* name, unsigned int id);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int id, void* obj);
    int unk0;
    TokenRegistrar reg;
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver() {}
};
}

namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public HashBase {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int mask, unsigned int flags);
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x28) / 4];
};

class GUIStartMenu : public GUIScene {
public:
    GUIStartMenu();
    GUIStartMenu(const GUIStartMenu& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUIStartMenu();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

// FUNCTION: 0x0072E910
GUI::GUIStartMenu::GUIStartMenu()
    : GUIScene(L"StartMenu", L"startmenu2", 3, 0, 0), data(std::wstring())
{
    std::wstring name(L"GUIStartMenu");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int id = Crc32Wide(name.capacity >= 8 ? *(void**)name.storage : (void*)name.storage, name.size);
    tm->SetObject(id, this);
    tm->reg.Register(&name, id);
}
