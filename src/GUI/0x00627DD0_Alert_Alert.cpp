#define DAO_GFF_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#undef DAO_GFF_WSTRING_OPERATIONS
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
 Attribute(const T&); Attribute(const std::wstring&); ~Attribute();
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
 __forceinline void AddNamedAttribute(unsigned key, void* attribute, void* name) { AddMember(key,attribute); SetMemberName(name,key); }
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
#define ADD(n, a) { std::wstring name(L##n); unsigned key = Crc32Wide(name._Myptr(), name.size()); AddNamedAttribute(key, &a, &name); }
// FUNCTION: 0x00627DD0
Alert::Alert() : a58(0u), a68((unsigned)-1), a78(std::wstring()), aA0(std::wstring()), aC8(std::wstring()), aF0(false), a100(std::wstring()), a128(std::wstring()), a150(true), a160(0), a170(false)
{
 ADD("Type",a58); ADD("ObjectID",a68); ADD("Portrait",a78); ADD("QuestResRef",aA0); ADD("QuestName",aC8); ADD("QuestCompleted",aF0); ADD("CustomText",a100); ADD("CustomIcon",a128); ADD("New",a150); ADD("IntegerArg",a160); ADD("WasUber",a170);
}



