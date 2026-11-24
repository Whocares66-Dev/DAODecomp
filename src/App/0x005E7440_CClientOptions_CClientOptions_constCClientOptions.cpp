#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
// Candidate for 0x005E7440 CClientOptions::CClientOptions(const CClientOptions&).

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
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    void DestroyAll(char freeStorage);
    int pad[4];
};
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
struct unk_ptr { };
}

struct unk_8byte { int pad[2]; };



namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute() {}
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};
class NamedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute(const Attribute& other);
    virtual ~Attribute();
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    Attribute(const Attribute& other);
    virtual ~Attribute();
    virtual void FindMember();
};
template <class L, class S, class N>
class Attribute<int, L, S, N> : public IAttribute, public Messages::Observable {
public:
    Attribute(const Attribute& other) throw();
    virtual ~Attribute();
};
template <class L, class S, class N>
class Attribute<bool, L, S, N> : public IAttribute, public Messages::Observable {
public:
    Attribute(const Attribute& other) throw();
    virtual ~Attribute();
};
template <class L, class S, class N>
class Attribute<float, L, S, N> : public IAttribute, public Messages::Observable {
public:
    Attribute(const Attribute& other) throw();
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
    SmartObject(const SmartObject& other);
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
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
    unsigned int pad[4];
};
}

class DebugOptions {
public:
    DebugOptions(const DebugOptions& other);
    ~DebugOptions();
    char data[0x2F8];
};

class CClientOptions : public SmartData::SmartObject {
public:
    CClientOptions(const CClientOptions& other);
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
    std::vector<float> v56C;
    DebugOptions d57C;
    ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> > v874;
    ECBase::ECDynArray<AttrS> v884;
    std::vector<unk_8byte> v894;
    AttrDS a8A4;
    char pad_8B4[0xC];
    AttrI a8C0;
    std::vector<unsigned int> v8D0;
    AttrI a8E0;          // refreshRateIndex
    AttrDI a8F0;
    char pad_900[0xC];
    AttrI a90C;
    std::vector<unsigned int> v91C;
    AttrI a92C;          // anisotropicIndex
    unsigned char unk93C;
};

// FUNCTION: 0x005E7440
CClientOptions::CClientOptions(const CClientOptions& other)
    : SmartData::SmartObject(other),
      a58(other.a58), a68(other.a68), a78(other.a78), a88(other.a88), a98(other.a98),
      aA8(other.aA8), aB8(other.aB8), aC8(other.aC8), aD8(other.aD8), aE8(other.aE8),
      aF8(other.aF8), a108(other.a108), a118(other.a118), a140(other.a140), a168(other.a168),
      a190(other.a190), a1A0(other.a1A0), a1C8(other.a1C8), a1D8(other.a1D8), a1E8(other.a1E8),
      a1F8(other.a1F8), a208(other.a208), a230(other.a230), a240(other.a240), a250(other.a250),
      a260(other.a260), a270(other.a270), a280(other.a280), a290(other.a290), a2A0(other.a2A0),
      a2B0(other.a2B0), a2C0(other.a2C0), a2D0(other.a2D0), a2E0(other.a2E0), a2F0(other.a2F0),
      a300(other.a300), a310(other.a310), a320(other.a320), a330(other.a330), a340(other.a340),
      a350(other.a350), a360(other.a360), a370(other.a370), a380(other.a380), a390(other.a390),
      a3A0(other.a3A0), a3B0(other.a3B0), a3C0(other.a3C0), a3D0(other.a3D0), a3E0(other.a3E0),
      a3F0(other.a3F0), a400(other.a400), a410(other.a410), a420(other.a420), a430(other.a430),
      a440(other.a440), a450(other.a450), a460(other.a460), a470(other.a470), a480(other.a480),
      a490(other.a490), a4A0(other.a4A0), a4B0(other.a4B0), a4C0(other.a4C0), a4D0(other.a4D0),
      a4E0(other.a4E0), a4F0(other.a4F0), a500(other.a500), a510(other.a510), a520(other.a520),
      a530(other.a530), a540(other.a540), w550(other.w550), v56C(other.v56C), d57C(other.d57C),
      v874(other.v874), v884(other.v884), v894(other.v894), a8A4(other.a8A4), a8C0(other.a8C0),
      v8D0(other.v8D0), a8E0(other.a8E0), a8F0(other.a8F0), a90C(other.a90C), v91C(other.v91C),
      a92C(other.a92C)
{
    unk93C = other.unk93C;
}

