// Candidate for 0x0072D440 GUI::GUIGeneralScoreboard::GUIGeneralScoreboard

namespace std {
class wstring {
public:
    int unk0;
    int storage[4];
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* c_str() const
    {
        const wchar_t* p = *(const wchar_t**)storage;
        if (capacity < 8) {
            p = (const wchar_t*)storage;
        }
        return p;
    }
};

template <class T>
class vector {
public:
    int pad[4];
    vector(unsigned count);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

namespace ECBase {
template<class T> class ECDynArray;
template<class T> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class SmartObject;
class IAttribute {
public:
 virtual void FindMember();
 virtual ~IAttribute();
 virtual void HasMember();
 virtual void AddMember(unsigned key, void* value);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(const std::wstring& name, unsigned key);
};
struct IndexedPointerMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
class TokenManager {
public:
 int unk0;
 IAttribute registry;
 static TokenManager* Get();
 void SetObject(unsigned key, SmartObject* obj);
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
    int pad0;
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
};
}

namespace Messages {
class Observable {
public:
 virtual ~Observable();
 virtual void AddObserver();
 virtual void RemoveObserver();
 virtual void NotifyObservers();
 int pad[0x34/4];
};
}
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >, NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void FindMember();
 virtual ~Attribute();
 virtual void AddMember(unsigned key, void* value);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(const std::wstring& name, unsigned key);
};
typedef Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >, NamedMemberLookup,InternalStorage,ObserverNotification> MemberAttribute;
class SmartObject : public Messages::MessageObserver, public MemberAttribute {
public:
 virtual ~SmartObject();
};
}
namespace GUI { class GeneralScoreboardEntry; }
namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> {
public:
 Attribute(const std::vector<void*>& array);
 ~Attribute();
 int pad[7];
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned b, unsigned flags);
 virtual void OnShow();
 virtual void Close();
 virtual void Hide();
 virtual ~GUIScene();
 virtual void OnNotify(void* message);
 int pad0[(0xc0 - 0x58)/4];
};
class GUIGeneralScoreboard : public GUIScene {
public:
 GUIGeneralScoreboard();
 virtual void GetClassInfo();
 virtual void* Clone();
 virtual void* RegisterClass();
 virtual ~GUIGeneralScoreboard();
 virtual void OnShow();
 virtual void Close();
 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUIGeneralScoreboard_data;
};
}

// FUNCTION: 0x0072D440
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard()
    : GUIScene(L"GeneralScoreboard", L"GeneralScoreboard", 5, 0, 0)
    , GUIGeneralScoreboard_data(std::vector<void*>(0))
{
    {
        std::wstring name(L"GeneralScoreboard");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = Crc32Wide(name.c_str(), name.size);
        tm->SetObject(key, this);
        tm->registry.SetMemberName(name, key);
    }
    {
        std::wstring entries(L"Entries");
        unsigned key = Crc32Wide(entries.c_str(), entries.size);
        SmartData::IAttribute* attr = this;
        attr->AddMember(key, &GUIGeneralScoreboard_data);
        attr->SetMemberName(entries, key);
    }
}

