// Match the concrete base slots used by SmartObject's verified constructor.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These headers carry mutually exclusive declarations of the observer bases
// and private vector implementations. Keep each set in its own scope.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}
// Word-aligned storage keeps the VC8 constructor frame used for these temporaries.
struct WideStringStorage { unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)]; };
__forceinline void* operator new(size_t, WideStringStorage* storage) throw() { return storage->words; }
class LocalWideString {
    WideStringStorage storage;
public:
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage.words); }
    __forceinline LocalWideString(const wchar_t* text) { new (&storage) std::wstring(text); }
    __forceinline ~LocalWideString() { value().~basic_string(); }
};
namespace Gff4 {
class BlockRef;
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);

    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);

    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void* CreateMemberIterator();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute() {}
    Attribute(const float& value) throw();
    ~Attribute();
    int pad0[4];
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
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
        LocalWideString aStorage(L"X");
        std::wstring& a = aStorage.value();
        unsigned int crc;
        void* data = const_cast<wchar_t*>(a.c_str());
        crc = Crc32Wide(data, a.size());
        attr->AddMember(crc, &x);
        attr->SetMemberName(&a, crc);
    }
    {
        LocalWideString bStorage(L"Y");
        std::wstring& b = bStorage.value();
        unsigned int crc;
        void* data = const_cast<wchar_t*>(b.c_str());
        crc = Crc32Wide(data, b.size());
        attr->AddMember(crc, &y);
        attr->SetMemberName(&b, crc);
    }
}


