#include "Messages/MessageObserver.h"

// The ConversationRecord vtable inherits these implementations from IAttribute.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace std {
template<> vector<void*>::vector(size_type);
template<> void vector<void*>::_Tidy();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// MessageObserver.h already supplies the receiver and observer bases.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#define vector ObserverVector
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef vector

namespace ECBase {
template <class K, class V, class P> class ECHashMap {
public:
    int pad;
};
template <class K> class ECHashParams {
public:
    int pad;
};
}

class ConversationLine;

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class AttrB {
public:
    virtual ~AttrB();
    int pad;
};
template <class T, class L, class S, class N> class Attribute : public IAttribute, public AttrB {
public:
    Attribute(const std::vector<void*>& value);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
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
    int pad0[12];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class ConversationRecord : public SmartData::SmartObject {
public:
    ConversationRecord();
    SmartData::Attribute<ECBase::ECDynArray<ConversationLine*>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    virtual ~ConversationRecord();
};

// Keep the local string in pointer-aligned storage to match the original stack frame.
struct LocalPlacement {};
inline void* operator new(size_t, void* address, LocalPlacement) { return address; }
class LocalName {
public:
    __forceinline explicit LocalName(const wchar_t* text) { new (storage, LocalPlacement()) std::wstring(text); }
    ~LocalName() { get().~basic_string(); }
    std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage); }
private:
    void* storage[sizeof(std::wstring) / sizeof(void*)];
};

// FUNCTION: 0x006F3530
ConversationRecord::ConversationRecord() : attr(std::vector<void*>(0)) {
    LocalName localName(L"ConversationLines");
    std::wstring& name = localName.get();
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* self = this;
    self->AddMember(key, &attr);
    self->SetMemberName(&name, key);
}
