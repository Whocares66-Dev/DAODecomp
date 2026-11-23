#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES

namespace ECBase {
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
}
namespace SmartData {
class NoMemberLookup {}; class ObjectIDMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute {
public:
 Attribute(const T&); ~Attribute();
 virtual void* FindMember(unsigned); virtual void vf1(); virtual void vf2(); virtual void AddMember(unsigned,void*); virtual void vf4(); virtual unsigned char SetMemberName(void*,unsigned);
 int pad[3];
};
template<class K,class V,class P,class L,class S,class N>
class Attribute<ECBase::ECHashMap<K,V,P>,L,S,N> : public IAttribute, public Messages::Observable {
public:
 virtual ~Attribute();
 virtual void* FindMember(unsigned); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void* GetMemberName(unsigned);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
 virtual void* CreateMemberIterator();
 int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~SmartObject();
 __forceinline void AddNamedAttribute(ECBase::ECString name, void* attribute) {
     unsigned key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     AddMember(key, attribute);
     SetMemberName(&name, key);
 }
};
}

typedef SmartData::Attribute<unsigned,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> UIntAttr;
typedef SmartData::Attribute<unsigned,SmartData::ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IdAttr;
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StringAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IntAttr;
template<> __declspec(nothrow) IdAttr::Attribute(const unsigned&);
template<> __declspec(nothrow) UIntAttr::Attribute(const unsigned&);
template<> __declspec(nothrow) IntAttr::Attribute(const int&);
template<> __declspec(nothrow) BoolAttr::Attribute(const bool&);
class Alert : public SmartData::SmartObject {
public:
 UIntAttr a58; IdAttr a68; StringAttr a78; int pad2[6]; StringAttr aA0; int pad3[6]; StringAttr aC8; int pad4[6]; BoolAttr aF0; StringAttr a100; int pad6[6]; StringAttr a128; int pad7[6]; BoolAttr a150; IntAttr a160; BoolAttr a170;
 Alert(); virtual ~Alert();
};
// FUNCTION: 0x00627DD0
Alert::Alert()
    : a58(0u), a68((unsigned)-1), a78(ECBase::ECString()), aA0(ECBase::ECString()),
      aC8(ECBase::ECString()), aF0(false), a100(ECBase::ECString()), a128(ECBase::ECString()),
      a150(true), a160(0), a170(false)
{
    AddNamedAttribute(L"Type", &a58);
    AddNamedAttribute(L"ObjectID", &a68);
    AddNamedAttribute(L"Portrait", &a78);
    AddNamedAttribute(L"QuestResRef", &aA0);
    AddNamedAttribute(L"QuestName", &aC8);
    AddNamedAttribute(L"QuestCompleted", &aF0);
    AddNamedAttribute(L"CustomText", &a100);
    AddNamedAttribute(L"CustomIcon", &a128);
    AddNamedAttribute(L"New", &a150);
    AddNamedAttribute(L"IntegerArg", &a160);
    AddNamedAttribute(L"WasUber", &a170);
}
