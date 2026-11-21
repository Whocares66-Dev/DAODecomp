namespace std {
struct wstring {
    int allocator;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned size;
    unsigned cap;
    wstring();
    wstring(const wchar_t*);
    ~wstring();
};
}

unsigned __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
class ECString;
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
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
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
};
class Observable {
public:
    virtual ~Observable();
    int pad[13];
};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned key);
};

template<class T> struct AttrSize { enum { words = 10 }; };
template<> struct AttrSize<unsigned> { enum { words = 4 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value);
    ~Attribute();
    int pad[AttrSize<T>::words];
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring& value);
    ~Attribute();
    int pad[10];
};

template<>
class Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,
                NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned key);
};
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification> MemberAttribute;

class SmartObject : public Messages::MessageObserver, public MemberAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned key, SmartObject* object);
    int unk0;
    MemberAttribute names;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename,
             int layer, unsigned behaviourMask, unsigned movieFlags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    int pad[(0xc0 - 0x58) / 4];
};
class GUICredits : public GUIScene {
public:
    GUICredits();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICredits();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attrUInt;
    std::wstring credits;
};
}

// FUNCTION: 0x0071F980
GUI::GUICredits::GUICredits()
    : GUIScene(L"Credits", L"Credits", 6, 0, 0x20),
      attrString(std::wstring()), attrUInt(0), credits()
{
    SmartData::IAttribute* h = this;
    {
        std::wstring name(L"GUICredits");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        void* p = name.ptr;
        if (name.cap < 8) p = name.buf;
        unsigned key = Crc32Wide(p, name.size);
        tm->SetObject(key, this);
        tm->names.SetMemberName(&name, key);
    }
    {
        std::wstring name(L"CreditsText");
        void* p = name.ptr;
        if (name.cap < 8) p = name.buf;
        unsigned key = Crc32Wide(p, name.size);
        h->AddMember(key, &attrString);
        h->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"CreditsNewlines");
        void* p = name.ptr;
        if (name.cap < 8) p = name.buf;
        unsigned key = Crc32Wide(p, name.size);
        h->AddMember(key, &attrUInt);
        h->SetMemberName(&name, key);
    }
}
