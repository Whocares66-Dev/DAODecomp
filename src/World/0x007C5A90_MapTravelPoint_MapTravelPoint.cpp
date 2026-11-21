namespace Gff4 {
class BlockRef;
}

namespace std {
class wstring {
public:
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    unsigned int size;      // +0x14
    unsigned int capacity;  // +0x18
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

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
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute() {}
    Attribute(const float& value) throw();
    ~Attribute();
    int pad0[4];
};
}
namespace Messages { class Observable { public: virtual ~Observable() {} int pad4; }; }
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedAttr;

typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttr;

class MapTravelPoint : public SmartData::SmartObject {
public:
    MapTravelPoint();
    virtual ~MapTravelPoint();
    int pad0[(0x58 - 0x28) / 4];
    FloatAttr x;   // +0x58
    FloatAttr y;   // +0x68
};

// FUNCTION: 0x007C5A90
MapTravelPoint::MapTravelPoint() : x(0.0f), y(0.0f)
{

    NamedAttr* attr = this;
    {
        std::wstring a(L"X");
        unsigned int crc;
        void* data = a.ptr;
        if (a.capacity >= 8) data = a.ptr; else data = &a.ptr;
        crc = Crc32Wide(data, a.size);
        attr->AddMember(crc, &x);
        attr->SetMemberName(&a, crc);
    }
    {
        std::wstring b(L"Y");
        unsigned int crc;
        void* data = b.ptr;
        if (b.capacity < 8) data = &b.ptr;
        crc = Crc32Wide(data, b.size);
        attr->AddMember(crc, &y);
        attr->SetMemberName(&b, crc);
    }
}


