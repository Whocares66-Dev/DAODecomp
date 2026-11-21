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

class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData { class IAttribute; }
namespace Messages { class Observable { public: virtual ~Observable(); int pad[13]; }; }
namespace std {
class wstring {
public:
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad0[4];
    Attribute(float* value) throw();
    ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class MapTravelPoint : public SmartData::SmartObject {
public:
    MapTravelPoint(float fx, float fy);
    virtual ~MapTravelPoint();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> x, y;
};
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedAttribute;

// FUNCTION: 0x007C5C10
MapTravelPoint::MapTravelPoint(float fx, float fy)
    : x(&fx), y(&fy)
{
    {
        std::wstring s(L"X");
        void* data = s.capacity >= 8 ? s.ptr : (void*)&s.ptr;
        unsigned int h = Crc32Wide(data, s.size);
        NamedAttribute* na = this;
        na->AddMember(h, &x);
        na->SetMemberName(&s, h);
    }
    {
        unsigned int h;
        std::wstring s(L"Y");
        void* data = s.capacity >= 8 ? s.ptr : (void*)&s.ptr;
        h = Crc32Wide(data, s.size);
        NamedAttribute* na = this;
        na->AddMember(h, &y);
        na->SetMemberName(&s, h);
    }
}
