#include "Messages/Observer.h"
#include "ShowBookFrontMessage.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> struct ECHashMap {}; }
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int size;
    unsigned int cap;
};
}

namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
class IAttribute;
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    Attribute(const T& v) throw();
    ~Attribute();
    virtual void SetValue(T v);
    int unk[3];
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
};
class NamedAttrMap {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void AddMember(unsigned int key, void* value);
    virtual void s4();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int pad0;
    NamedAttrMap inner4;
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template <class T> void RegisterText(const std::wstring& name);
};

struct ShowBookContentsMessage {};

struct HideBookFrontMessage {};
struct HideBookBackMessage {};

unsigned int Crc32Wide(void* data, int length);

__forceinline const std::wstring* strptr(const std::wstring& s) { return &s; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int a; };
class MessageObserver : public MessageReceiver, public Observer {};
}
namespace SmartData {
class AttributeHashInner { public: virtual ~AttributeHashInner(); int d[13]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring* name, const std::wstring* filename, int layer, unsigned int b, unsigned int flags);
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    void Close();
    char pad[0x68];
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback();
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
    void SetShowContents(bool show);
    void Close();
};
}

// FUNCTION: 0x007178B0
GUI::GUIBookback::GUIBookback()
    : GUIScene(strptr(L"BookBack"), strptr(L"BookBack"), 2, 0, 0),
      attr0C0(false), attr0D0(false)
{
    {
        std::wstring g(L"GUIBookback");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int crc = Crc32Wide(g.cap >= 8 ? (void*)g.ptr : (void*)g.buf, g.size);
        tm->SetObject(crc, this);
        tm->inner4.SetMemberName(&g, crc);
    }
    {
        std::wstring s(L"ShowContents");
        unsigned int crc = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        reinterpret_cast<SmartData::NamedAttrMap*>(static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this))->AddMember(crc, &attr0C0);
        reinterpret_cast<SmartData::NamedAttrMap*>(static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"ShowBlack");
        unsigned int crc = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        reinterpret_cast<SmartData::NamedAttrMap*>(static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this))->AddMember(crc, &attr0D0);
        reinterpret_cast<SmartData::NamedAttrMap*>(static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this))->SetMemberName(&s, crc);
    }
    {
        std::wstring n(L"ShowBookContentsMessage");
        MessageFactoryRegistry::Get()->RegisterText<ShowBookContentsMessage>(n);
    }
    {
        std::wstring n(L"ShowBookFrontMessage");
        MessageFactoryRegistry::Get()->RegisterText<ShowBookFrontMessage>(n);
    }
    {
        std::wstring n(L"HideBookFrontMessage");
        MessageFactoryRegistry::Get()->RegisterText<HideBookFrontMessage>(n);
    }
    {
        std::wstring n(L"HideBookBackMessage");
        MessageFactoryRegistry::Get()->RegisterText<HideBookBackMessage>(n);
    }
}
