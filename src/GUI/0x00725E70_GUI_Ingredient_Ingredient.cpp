namespace Messages {
struct ClassInfo { void* unk0; void* parent; };
class MessageReceiver { public: MessageReceiver(); virtual ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
}
#include "Messages/IObservable.h"
class Stub {
public:
    void* GetAddress_0xC();
    class TailCallVirtual {
    public:
        void TailCallVirtual_0xC(void* owner);
    };
};
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



namespace std { class wstring { public: int pad; int storage[4]; unsigned size; unsigned capacity; wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring(); const wchar_t* data() const { return capacity >= 8 ? (const wchar_t*)storage[0] : (const wchar_t*)storage; } }; }
namespace ECBase { struct ECString { int pad[7]; }; template<class T> struct ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T,class L,class S,class N> class Attribute : public IAttribute, public Messages::Observable { public:
 Attribute(const T&); ~Attribute();
 virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* GetOwner(); virtual void* CreateMemberIterator();
 char pad[(sizeof(T)==4)?8:(sizeof(T)==28)?32:52];
};
template<class L,class S,class N> class Attribute<int,L,S,N> : public IAttribute, public Messages::Observable { public:
 Attribute(const int&) throw(); ~Attribute() throw();
 virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* GetOwner();
 int pad[2];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
class CResRef { public: char data[65]; CResRef() {} CResRef(const std::wstring&); };
class ItemTemplate { public: static void ReadDisplay(CResRef*,void*,void*,std::wstring*,void*); };
unsigned int __cdecl Crc32Wide(const void*,int);
namespace GUI { class Ingredient : public SmartData::SmartObject { public:
 std::wstring name58;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr74,attr9C;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC4,attrD4;
 std::wstring nameE4;
 Ingredient(const std::wstring&,int); virtual ~Ingredient();
}; }
#pragma pack(push, 1)
// FUNCTION: 0x00725E70
GUI::Ingredient::Ingredient(const std::wstring& name, int count) : name58(name), attr74((const ECBase::ECString&)std::wstring()), attr9C((const ECBase::ECString&)std::wstring()), attrC4(count), attrD4(0), nameE4() {
 { std::wstring n(L"Name"); unsigned int id=Crc32Wide(n.data(),(int)n.size); ((SmartData::IAttribute*)this)->AddMember(id,&attr74); ((SmartData::IAttribute*)this)->SetMemberName(&n,id); }
 { std::wstring n(L"Icon"); unsigned int id=Crc32Wide(n.data(),(int)n.size); ((SmartData::IAttribute*)this)->AddMember(id,&attr9C); ((SmartData::IAttribute*)this)->SetMemberName(&n,id); }
 { std::wstring n(L"Need"); unsigned int id=Crc32Wide(n.data(),(int)n.size); ((SmartData::IAttribute*)this)->AddMember(id,&attrC4); ((SmartData::IAttribute*)this)->SetMemberName(&n,id); }
 { std::wstring n(L"Have"); unsigned int id=Crc32Wide(n.data(),(int)n.size); ((SmartData::IAttribute*)this)->AddMember(id,&attrD4); ((SmartData::IAttribute*)this)->SetMemberName(&n,id); }
 int out; struct { char pad0[3]; CResRef ref; std::wstring temp; } display; display.ref.CResRef::CResRef(name); ItemTemplate::ReadDisplay(&display.ref, ((Stub*)&attr74)->GetAddress_0xC(), ((Stub*)&attr9C)->GetAddress_0xC(), &display.temp, &out);
}


#pragma pack(pop)
