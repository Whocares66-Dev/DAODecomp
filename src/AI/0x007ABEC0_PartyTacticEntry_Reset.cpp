// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace SmartData {
struct NamedMemberLookup { };
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual ~AttrBase();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};

template<class A, class B, class C, class D>
class Attribute : public AttrBase, public AttrSub {
public:
    ~Attribute();
    virtual void SetValue(A v);
    int pad[2];
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public AttrBase, public AttrSub {
public:
    ~Attribute();
    virtual void SetValue(const ECBase::ECString& v);
    int pad[8];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, int*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    int pad[11];
};
}

class PartyTacticEntry : public SmartData::SmartObject {
public:
    virtual ~PartyTacticEntry();
    void Reset();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> target;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> targetId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> condition;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> conditionId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> command;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandParam;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandItem;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemIcon;
    ECBase::ECString itemTag;
    ECBase::ECString itemResRef;
};

namespace {
// An expression temporary avoids VC8 treating a named string as a GS buffer.
// Inline the derived constructor so SetValue uses the temporary address rather
// than the base constructor return value, as in the original call sequence.
struct EmptyString : ECBase::ECString {
    __forceinline EmptyString() : ECBase::ECString(L"") {}
};
}

// FUNCTION: 0x007ABEC0
void PartyTacticEntry::Reset()
{
    enabled.SetValue(true);
    target.SetValue(0);
    condition.SetValue(0);
    command.SetValue(0);
    commandParam.SetValue(0);
    commandItem.SetValue(-1);
    itemName.SetValue(EmptyString());
    itemIcon.SetValue(EmptyString());
    itemResRef.Assign(L"");
    itemTag.Assign(L"");
}
