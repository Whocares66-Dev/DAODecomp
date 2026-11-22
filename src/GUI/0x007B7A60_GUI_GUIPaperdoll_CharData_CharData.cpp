// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007B7A60 GUI::GUIPaperdoll::CharData::CharData (default constructor)

unsigned int Crc32Wide(void* data, int length);

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int lead;
    void* data;
    int pad1[3];
    unsigned int size;
    unsigned int capacity;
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
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
class ECString {
public:
    int pad[10];
};
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void _Tidy() throw();
    ~ECDynArray() { _Tidy(); }
    int pad[4];
};
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace SmartData {
struct NoMemberLookup { };
struct IndexedMemberLookup { };
struct NamedMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class IAttribute {
public:
    virtual void FindMember();
    virtual void vf01();
    virtual bool HasMember(unsigned int id);
};

template<class T, class L, class S, class N>
class Attribute {
public:
    template<class V> Attribute(const V& value);
    Attribute(const Attribute& other);
    ~Attribute();
    int data;
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrSub {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    int pad[2];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

template<>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const int& v) throw();
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int data;
};

template<>
class Attribute<unsigned char, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const unsigned char& v) throw();
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int data;
};

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[11];
};
}

namespace GUI {
namespace GUIPaperdoll {
class CharData : public SmartData::SmartObject {
public:
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloatArr;
    typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
    typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUChar;

    CharData();
    ~CharData();

    AttrUChar a58;
    int pad58[3];
    AttrInt a68;
    int pad68[3];
    AttrInt a78;
    int pad78[3];
    AttrInt a88;
    int pad88[3];
    AttrStr a98;
    int pad98[9];
    AttrUIntArr aC0;
    int padC0[6];
    AttrIntArr aDC;
    int padDC[6];
    AttrIntArr aF8;
    int padF8[6];
    AttrFloatArr a114;
    int pad114[6];
    AttrStr a130;
};
}
}

// FUNCTION: 0x007B7A60
GUI::GUIPaperdoll::CharData::CharData()
    : SmartData::SmartObject(), a58(0), a68(0), a78(0), a88(0),
      a98(std::wstring()), aC0(ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      aDC(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      aF8(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      a114(std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      a130(std::wstring())
{
    SmartData::SmartAttribute* attr = this;
    unsigned int key;
    {
        std::wstring name(L"Gender");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a58);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Race");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a68);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Class");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a78);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Background");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a88);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Name");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a98);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AttributeIDs");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&aC0);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AttributePoints");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&aDC);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Abilities");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&aF8);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Filename");
        key = Crc32Wide(name.capacity >= 8 ? name.data : (void*)&name.data, name.size);
        attr->AddMember(key,&a130);
        attr->SetMemberName(&name, key);
    }
}



