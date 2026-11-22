#define protected public
#include <string>
#undef protected
#include "Messages/MessageReceiver.h"
// The observer header carries a different revision of MessageReceiver.
#define MessageReceiver ObserverMessageReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#include "SmartData/IAttribute.h"
// Isolate the legacy container and the companion declarations in these headers.
#define std ObserverStd
#define Observer StandaloneObserver
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef Observer
#undef std
#define std ObservableStd
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

typedef char CheckStringSize[sizeof(std::wstring) == 28 ? 1 : -1];
typedef char CheckObjectSize[sizeof(Messages::MessageObserver) == 28 ? 1 : -1];
// Integer-backed storage retains the original non-GS stack representation.
class LocalWideString {
    unsigned int storage[sizeof(std::wstring) / sizeof(unsigned int)];
public:
    __forceinline LocalWideString(const wchar_t* text) throw() { new (storage) std::wstring(text); }
    __forceinline ~LocalWideString() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage); }
};

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct TlkString {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    virtual ~Attribute();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddMember(unsigned int key, void* value);
    virtual void Slot4();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x28];
};
}

namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject {
public:
    AppearanceSliderGroup(void* name);
    virtual ~AppearanceSliderGroup();
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    char pad1[0x30];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
};
}

// FUNCTION: 0x007381D0
GUI::AppearanceSliderGroup::AppearanceSliderGroup(void* name)
    : attr58(*(SmartData::TlkString*)name), attr8c(true)
{
    typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
    unsigned int key;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* base = this;
    {
        LocalWideString storage(L"Name");
        std::wstring& s = storage.get();
        wchar_t* data;
        if (s._Myres >= 8) data = s._Bx._Ptr;
        else data = s._Bx._Buf;
        key = Crc32Wide(data, s._Mysize);
        base->AddMember(key, &attr58);
        base->SetMemberName(&s, key);
    }
    {
        LocalWideString storage(L"Enabled");
        std::wstring& s = storage.get();
        wchar_t* data;
        if (s._Myres >= 8) data = s._Bx._Ptr;
        else data = s._Bx._Buf;
        key = Crc32Wide(data, s._Mysize);
        base->AddMember(key, &attr8c);
        base->SetMemberName(&s, key);
    }
}
