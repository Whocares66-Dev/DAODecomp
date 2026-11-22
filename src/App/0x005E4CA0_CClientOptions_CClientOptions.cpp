
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x005E4CA0 CClientOptions::~CClientOptions. Check: python tools/daocheck.py <this file>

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
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};

class Observable {
public:
    virtual ~Observable();
    int pad[2];
};
}

namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
struct unk_ptr { };
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    unsigned int pad[7];
};
}

namespace SmartData {
class IAttribute {
public:
    virtual IAttribute* FindMember();
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};
class NamedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual IAttribute* FindMember();
    virtual ~Attribute();
};

class TokenInner {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int Lookup(std::wstring& name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenInner inner4;
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrI;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrB;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrF;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrS;
typedef SmartData::Attribute<ECBase::ECDynArray<AttrI>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDI;
typedef SmartData::Attribute<ECBase::ECDynArray<AttrS>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDS;

namespace std {
template<class T> class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    unsigned int pad[3];
};
template<> class vector<void*> {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int pad[3];
};
template<> class vector<AttrS> {
public:
    ~vector();
    unsigned int pad[3];
};
}

class DebugOptions {
public:
    ~DebugOptions();
    char data[0x2F8];
};

class CClientOptions : public SmartData::SmartObject {
public:
    virtual ~CClientOptions();

    char pad0[0x2C];
    AttrI a58;
    AttrI a68;
    AttrI a78;
    AttrB a88;
    AttrB a98;
    AttrI aA8;
    AttrB aB8;
    AttrB aC8;
    AttrB aD8;
    AttrB aE8;
    AttrB aF8;
    AttrB a108;
    AttrS a118;
    char pad_128[0x18];
    AttrS a140;
    char pad_150[0x18];
    AttrS a168;
    char pad_178[0x18];
    AttrF a190;
    AttrS a1A0;
    char pad_1B0[0x18];
    AttrI a1C8;
    AttrB a1D8;
    AttrB a1E8;
    AttrB a1F8;
    AttrS a208;
    char pad_218[0x18];
    AttrB a230;
    AttrB a240;
    AttrB a250;
    AttrB a260;
    AttrB a270;
    AttrB a280;
    AttrB a290;
    AttrB a2A0;
    AttrB a2B0;
    AttrB a2C0;
    AttrB a2D0;
    AttrB a2E0;
    AttrB a2F0;
    AttrB a300;
    AttrI a310;
    AttrB a320;
    AttrB a330;
    AttrB a340;
    AttrB a350;
    AttrF a360;
    AttrF a370;
    AttrB a380;
    AttrF a390;
    AttrB a3A0;
    AttrF a3B0;
    AttrB a3C0;
    AttrB a3D0;
    AttrF a3E0;
    AttrB a3F0;
    AttrB a400;
    AttrB a410;
    AttrI a420;
    AttrI a430;
    AttrI a440;          // refreshRate
    AttrB a450;          // useVSync
    AttrB a460;
    AttrB a470;
    AttrB a480;
    AttrF a490;
    AttrI a4A0;
    AttrB a4B0;
    AttrB a4C0;
    AttrI a4D0;
    AttrI a4E0;          // anisotropicFilteringLevel
    AttrI a4F0;
    AttrB a500;
    AttrB a510;
    AttrB a520;
    AttrB a530;
    AttrB a540;
    std::wstring w550;
    std::vector<void*> v56C;
    char pad_578[4];
    DebugOptions d57C;
    std::vector<ECBase::ECDynArray<ECBase::ECString> > v874;
    char pad_880[4];
    std::vector<AttrS> v884;
    char pad_890[4];
    std::vector<void*> v894;
    char pad_8A0[4];
    AttrDS a8A4;
    char pad_8B4[0xC];
    AttrI a8C0;
    std::vector<void*> v8D0;
    char pad_8DC[4];
    AttrI a8E0;          // refreshRateIndex
    AttrDI a8F0;
    char pad_900[0xC];
    AttrI a90C;
    std::vector<void*> v91C;
    char pad_928[4];
    AttrI a92C;          // anisotropicIndex
};

// FUNCTION: 0x005E4CA0
CClientOptions::~CClientOptions()
{
    unsigned int hash;
    {
        std::wstring name(L"ClientOptions");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        hash = tm->inner4.Lookup(name);
        tm->ClearObject(hash);
    }
    reinterpret_cast<ECBase::ECDynArray<ECBase::unk_ptr>*>(&v56C)->DestroyAll(0);
}

