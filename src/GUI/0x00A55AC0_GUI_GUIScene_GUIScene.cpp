// Candidate for 0x00A55AC0 GUI::GUIScene::GUIScene (the 5-argument constructor).

namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
struct ECString {
    int pad[1];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
class IAttribute;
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
    Attribute(const Attribute& other);
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad0;
    void* observableVftable;
    int pad[2];
    Attribute(const bool& value) throw();
    ~Attribute();
};
}

namespace std {
struct wstring {
    int pad0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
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
    int pad[1];
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
    void Observe(void* observable);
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
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
public:
    SmartObject();
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void* name, void* filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};
}

unsigned int Crc32Wide(void* data, int length);
__forceinline const bool& false_value(void*& p) { *(bool*)&p = false; return *(bool*)&p; }

// FUNCTION: 0x00A55AC0
GUI::GUIScene::GUIScene(void* name, void* filename, int layer, unsigned int b, unsigned int flags)
    : name(*(const std::wstring*)name), filename(*(const SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)filename),
      layer(layer), behaviourMask(b), movieFlags(flags), cached(false_value(name))
{
    SmartData::IAttribute* h = this;
    system = 0;
    shown = false;
    hiddenKept = false;
    field_0xBE = 0;
    field_0xBF = 0;
    {
        std::wstring key(L"Filename");
        void* data = key.ptr;
        if (key.capacity < 8) data = key.buf;
        name = (void*)Crc32Wide(data, key.size);
        h->AddMember((unsigned int)name, &this->filename);
        h->SetMemberName(&key, (unsigned int)name);
    }
    {
        std::wstring key(L"Cached");
        void* data = key.ptr;
        if (key.capacity < 8) data = key.buf;
        name = (void*)Crc32Wide(data, key.size);
        h->AddMember((unsigned int)name, &cached);
        h->SetMemberName(&key, (unsigned int)name);
    }
    this->Messages::Observer::Observe(&cached ? &cached.observableVftable : 0);
}
