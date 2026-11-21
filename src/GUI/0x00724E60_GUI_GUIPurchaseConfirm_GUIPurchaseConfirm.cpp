namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int alloc;
    wchar_t* ptr;
    int pad1[3];
    unsigned size;
    unsigned capacity;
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
    int pad0;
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
class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class Map, class Lookup, class Storage, class Notify> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
class AttrB { public: virtual ~AttrB(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
class TokenStore {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(std::wstring* key, unsigned crc);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned key, void* obj);
    int unk0;
    TokenStore store;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned b, unsigned flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
}

class ConfirmPurchaseMessage;
class CancelPurchaseMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class GUIPurchaseConfirm : public GUI::GUIScene {
public:
    GUIPurchaseConfirm();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPurchaseConfirm();
    virtual void OnShow();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x00724E60
GUI::GUIPurchaseConfirm::GUIPurchaseConfirm()
    : GUIScene(L"PurchaseConfirm", L"PurchaseConfirm", 6, 0, 0x20)
{
    {
        std::wstring key(L"PurchaseConfirm");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        wchar_t* data = key.ptr;
        if (key.capacity < 8) {
            data = (wchar_t*)&key.ptr;
        }
        unsigned crc = Crc32Wide(data, key.size);
        tm->SetObject(crc, this);
        tm->store.Register(&key, crc);
    }
    MessageFactoryRegistry::Get()->RegisterText<ConfirmPurchaseMessage>(L"ConfirmPurchaseMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelPurchaseMessage>(L"CancelPurchaseMessage");
}


