#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// This vftable uses the named base implementations. Consume the header's
// pure initializers as static constants, retaining the actual virtual methods.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include <string>
#include "Messages/Observer.h"

// Preserve the recovered VC8 string storage without an inline character array.
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t* text);
    ~basic_string();
    int head;
    void* ptr;
    int b[3];
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> struct ECHashMap;
template<class K> struct ECHashParams;
}

namespace SmartData {
struct NoMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute {
public:
    Attribute(const T& v) throw();
    ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

class Attr20 {
public:
    virtual void Slot0();
};

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedAttr;

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public NamedAttr, public Attr20 {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloat;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

class CCParty;

class CCPlayer : public SmartData::SmartObject {
public:
    CCPlayer(void* arg);
    virtual void vf14();
    virtual ~CCPlayer();
    char pad0[0x34];
    CCParty* party;
    int controlledId;
    int playerId;
    AttrFloat attrFloat64;
    int pad64[3];
    AttrBool attrBool74;
    int pad74[3];
    int playTime;
    int unk88;
};

// FUNCTION: 0x0069D600
CCPlayer::CCPlayer(void* arg)
    : party(0), controlledId(-1), playerId(0), attrFloat64(1.0f), attrBool74(false)
{
    playTime = 0;
    unk88 = 0;
    {
        std::wstring name(L"MapZoom");
        void* data = name.ptr;
        if (name.capacity < 8) {
            data = &name.ptr;
        }
        unsigned int key = Crc32Wide(data, name.size);
        NamedAttr* attrs = this;
        attrs->AddMember(key, &attrFloat64);
        attrs->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"LegendVisible");
        void* data = name.ptr;
        if (name.capacity < 8) {
            data = &name.ptr;
        }
        unsigned int key = Crc32Wide(data, name.size);
        NamedAttr* attrs = this;
        attrs->AddMember(key, &attrBool74);
        attrs->SetMemberName(&name, key);
    }
}

