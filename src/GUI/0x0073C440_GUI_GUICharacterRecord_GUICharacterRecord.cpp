// Candidate for 0x0073C440 GUI::GUICharacterRecord::GUICharacterRecord.

namespace std {
class wstring {
public:
    wstring(const wchar_t* text);
    wstring(const char* text);
    ~wstring();
    int u0;
    wchar_t* ptr;
    int u8;
    int uC;
    int u10;
    unsigned int length;
    unsigned int capacity;
    const wchar_t* Data() const { const wchar_t* p = ptr; if (capacity < 8) p = (const wchar_t*)(&ptr); return p; }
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
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char pad[0x10];
};

class MessageObserver : public MessageReceiver, public Observer {
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace SmartData {
class TokenObj {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Notify(void* name, unsigned int key);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    char pad0[4];
    TokenObj obj;
};

class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
class NamedMemberLookup {}; class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const float& v);
    ~Attribute();
    char pad[0x10];
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttribute;

class SmartObject : public Messages::MessageObserver, public NamedAttribute {
};
}

namespace GUI {
class GUIPaperdoll;
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnNotify(void*);
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    char pad0[0xc0 - 0x24];
};

class GUICharacterRecord : public GUIScene {
public:
    GUICharacterRecord();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICharacterRecord();
    virtual void OnShow();
    virtual void Close();
    GUIPaperdoll* paperdoll;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

// FUNCTION: 0x0073C440
GUI::GUICharacterRecord::GUICharacterRecord()
    : GUIScene(L"CharacterRecord", L"CharacterRecord", 3, 10, 0),
      paperdoll(0), attr(0.0f)
{
    {
        const std::wstring& n = std::wstring("GUICharacterRecord");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int crc = Crc32Wide(n.Data(), n.length);
        tm->SetObject(crc, this);
        tm->obj.Notify((void*)&n, crc);
    }
    {
        std::wstring g("GameCompletionPercentage");
        unsigned int crc2 = Crc32Wide(g.Data(), g.length);
        static_cast<SmartData::NamedAttribute*>(this)->AddMember(crc2, &attr);
        static_cast<SmartData::NamedAttribute*>(this)->SetMemberName(&g, crc2);
    }
}

