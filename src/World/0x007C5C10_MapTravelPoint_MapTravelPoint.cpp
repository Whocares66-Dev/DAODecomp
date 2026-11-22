#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// These headers contain overlapping reconstructions of the same classes.
namespace ObserverHeader {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef Observer
#undef std
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace std {
template<> wstring::basic_string(const wchar_t*);
template<> wstring::~basic_string();
}

struct WideStringStorage {
    unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)];
};
__forceinline void* operator new(size_t, WideStringStorage& storage) { return storage.words; }

class LocalWideString {
public:
    __forceinline LocalWideString(const wchar_t* value) { new (storage) std::wstring(value); }
    __forceinline ~LocalWideString() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage.words); }
private:
    WideStringStorage storage;
};

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int padC[12];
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
    virtual Messages::ClassInfo* GetClassInfo();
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
        LocalWideString local(L"X");
        std::wstring& s = local.get();
        void* data = (void*)s.c_str();
        unsigned int h = Crc32Wide(data, s.size());
        NamedAttribute* na = this;
        na->AddMember(h, &x);
        na->SetMemberName(&s, h);
    }
    {
        unsigned int h;
        LocalWideString local(L"Y");
        std::wstring& s = local.get();
        void* data = (void*)s.c_str();
        h = Crc32Wide(data, s.size());
        NamedAttribute* na = this;
        na->AddMember(h, &y);
        na->SetMemberName(&s, h);
    }
}
