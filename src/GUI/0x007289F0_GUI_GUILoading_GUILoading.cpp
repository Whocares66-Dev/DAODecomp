
// best attempt, score 39 (0 = match), Claude Haiku 5.5: score 39 (11 bytes differ, first at +0x107): frame 0x80, EH states, temps, vptr stores, mem-init order (GUIScene(L"Loading", L"load_town",...) with implicit temps, LocString temp with TlkAttr dtor, LocString size 0x28) all match. Remaining: register swap in body: original keeps TokenManager* in ebx and key in ebp; mine has tm in ebp, key in ebx. Tried declaration orders (tm first, key first, tm declared before name, const locals): no change. Suspect a different source shape for the Get/Crc block. Also aux vtable-name warnings for stand-ins (AttrBase slots should be SmartData::Attribute<ECHashMap...>::AddMember/SetMemberName; TlkAttr ctor is SmartData::Attribute<TlkString...>::Attribute). Stand-ins: wstring has 4 bytes before its buffer (buf at +4, size +0x14, cap +0x18); c_str uses unsigned cap<8 with ptr preloaded.
namespace std {
struct wstring {
    int unk0;
    wchar_t* ptr;
    int u8, uc, u10;
    int len;
    unsigned int cap;
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t* c_str() { wchar_t* p = ptr; if ((unsigned int)cap < 8) p = (wchar_t*)&ptr; return p; }
    int size() { return len; }
};
}

class TlkString;
namespace ECBase { template<class K, class V, class P> class ECHashMap; template<class K> class ECHashParams; }

class LocString {
public:
    LocString();
    void* self() { return this; }
    int unk0;
    int unk4;
    std::wstring text;
    int unkEnd;
};

namespace SmartData {
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class NamedMemberLookup {};
class IAttribute { public: virtual void FindMember(); virtual void vf1(); virtual void HasMember(void*); };
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual void SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBase;
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public: Attribute(void*); ~Attribute(); int pad[10];
};

class SmartAttr : public AttrBase, public AttrSub {
public:
    int pad[13];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartAttr {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int unk0;
    SmartAttr data;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnNotify(void* message);
    virtual void Close();
    virtual void Hide();
    int pad58[(0xc0 - 0x58) / 4];
};

class GUILoading : public GUIScene {
public:
    GUILoading();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUILoading_data;
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUILoading();
};
}

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x007289F0
GUI::GUILoading::GUILoading()
    : GUIScene(L"Loading", L"load_town", 8, 5, 0x10),
      GUILoading_data(LocString().self())
{
    {
        std::wstring name(L"GUILoading");
        SmartData::TokenManager* const tm = SmartData::TokenManager::Get();
        const unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.len);
        tm->SetObject(key, this);
        tm->data.SetMemberName(&name, key);
    }
    {
        std::wstring text(L"LoadingText");
        unsigned int key2 = Crc32Wide(text.c_str(), text.size());
        SmartData::AttrBase* ab = static_cast<SmartData::SmartAttr*>(this);
        ab->AddMember(key2, &GUILoading_data);
        ab->SetMemberName(&text, key2);
    }
}

