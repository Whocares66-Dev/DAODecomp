#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// This specialization inherits the IAttribute implementations of both methods.
// Use the same declarations as GUIMain for the two inherited vtable entries.
#define HasMember(parameter) HasMember(parameter); static const int hasMemberPureSpecifier
#define GetMemberId(parameter) GetMemberId(parameter); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"
namespace ECBase { template<class T> class ECDynArray;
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

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int data;
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrSub {
public:
    virtual void* FindMember(unsigned int token);
    virtual void NotifyObservers();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
    int pad[2];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

template<>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int data;
};

template<>
class Attribute<unsigned char, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int data;
};

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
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

    CharData(const CharData& other);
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

// Integer storage preserves the original VC8 stack/EH layout without exposing
// string internals or adding a second /GS buffer cookie. ECString owns its data.
namespace {
class MemberName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    MemberName(const MemberName&);
    MemberName& operator=(const MemberName&);
public:
    __forceinline ECBase::ECString& value() {
        return *reinterpret_cast<ECBase::ECString*>(storage);
    }
    __forceinline MemberName(const wchar_t* text) {
        value().ECBase::ECString::ECString(text);
    }
    __forceinline ~MemberName() { value().ECBase::ECString::~ECString(); }
};
}

// FUNCTION: 0x007B7FE0
GUI::GUIPaperdoll::CharData::CharData(const CharData& other)
    : SmartData::SmartObject(), a58(other.a58), a68(other.a68), a78(other.a78), a88(other.a88),
      a98(other.a98), aC0(other.aC0), aDC(other.aDC), aF8(other.aF8), a114(other.a114), a130(other.a130)
{
    SmartData::SmartAttribute* attr = this;
    unsigned int key;
    {
        MemberName name(L"Gender");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a58);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Race");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a68);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Class");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a78);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Background");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a88);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Name");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a98);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"AttributeIDs");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&aC0);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"AttributePoints");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&aDC);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Abilities");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&aF8);
        attr->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Filename");
        key = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
        attr->AddMember(key,&a130);
        attr->SetMemberName(&name.value(), key);
    }
}



