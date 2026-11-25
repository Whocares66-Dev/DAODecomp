#include <windows.h>
#include <xstring>
#undef RegisterClass
#undef GetClassInfo
#include "ECBase/ECString.h"

#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
namespace std {
template<> vector<unsigned int>::vector(size_type);
template<> void vector<unsigned int>::_Tidy();
}
#include "Messages/MessageObserver.h"

#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: __forceinline ECDynArray(unsigned n) : std::vector<T>(n) {}
};
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
}
class PRCInstalledContent; class PRCDownloadingContent; class PRCOffer;
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {}; class ObserverNotification {};
#define ATTRIBUTE_OVERRIDES virtual void* FindMember(unsigned int token); \
    virtual void AddMember(unsigned int key, void* value); \
    virtual void RemoveMember(unsigned int key); \
    virtual unsigned char SetMemberName(void* name, unsigned int key); \
    virtual void* GetMemberName(unsigned int key); \
    virtual void vf20(); \
    virtual void NotifyObservers(); \
    virtual void SetFromText(void* text); \
    virtual void* GetTextInto(void* outText); \
    virtual void* GetText(void* out); \
    virtual double GetNumber(); \
    virtual int* GetTypeTag(); \
    virtual bool SetFromAttribute(void* other);

template<class T> struct AttrSizeOf { enum { value=16 }; };
template<class T> struct AttrSizeOf<ECBase::ECDynArray<T> > { enum { value=28 }; };
template<> struct AttrSizeOf<ECBase::ECString> { enum { value=40 }; };
template<class T,class L,class S,class O> class Attribute : public IAttribute {
public:
    ATTRIBUTE_OVERRIDES
    Attribute(const std::vector<unsigned int>&); Attribute(const ECBase::ECString&); ~Attribute();
    virtual void Set(const ECBase::ECString&);
    int pad0[(AttrSizeOf<T>::value-4)/4];
};
template<class L,class S,class O> class Attribute<int,L,S,O> : public IAttribute {
public: ATTRIBUTE_OVERRIDES
    Attribute(const int&) throw(); ~Attribute(); virtual void Set(int); int pad0[3];
};
template<class L,class S,class O> class Attribute<bool,L,S,O> : public IAttribute {
public: ATTRIBUTE_OVERRIDES
    Attribute(const bool&) throw(); ~Attribute(); virtual void Set(bool); int pad0[3];
};
typedef Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> AttrMap;
// The map attribute's notification interface follows its IAttribute at +4.
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    ATTRIBUTE_OVERRIDES
    virtual ~Attribute();
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void Set(const ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >&);
    int unkC[12];
};
#undef ATTRIBUTE_OVERRIDES
class SmartObject : public Messages::MessageObserver, public AttrMap {
public:
    SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass();
    virtual ~SmartObject(); virtual void* GetOwner();
};
class TokenManager {
public:
    static TokenManager* Get(); void SetObject(unsigned,SmartObject*);
    int unk0; AttrMap names;
};
}

class ContentManager : public SmartData::SmartObject {
public:
    ContentManager(); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass();
    virtual ~ContentManager();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x78;
    SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup<PRCInstalledContent*>, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x88;
    SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup<PRCDownloadingContent*>, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xA4;
    SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup<PRCOffer*>, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xC0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xDC;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x104;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x12C;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x154;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x17C;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x18C;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x19C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x1AC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x1BC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x1CC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x1DC;
    char field_0x1EC;
    char pad1[3];
    std::vector<unsigned int> field_0x1F0;
};

// Construct real ECStrings in aligned storage: named basic_string locals would add
// a buffer /GS cookie beyond the original constructor's EH cookie. No layout fields are used.
class ContentString {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    ContentString(const ContentString&);
    ContentString& operator=(const ContentString&);
public:
    __forceinline ContentString(const wchar_t* s) { text().ECString::ECString(s); }
    __forceinline ~ContentString() { text().~ECString(); }
    __forceinline ECBase::ECString& text() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline operator const ECBase::ECString&() { return text(); }
    __forceinline const wchar_t* c_str() { return text().c_str(); }
    __forceinline unsigned size() { return text().size(); }
};

#pragma inline_depth(255)
// FUNCTION: 0x004AE9B0
ContentManager::ContentManager()
    : SmartData::SmartObject(),
      field_0x58(0),
      field_0x68(0),
      field_0x78(0),
      field_0x88(std::vector<unsigned int>(0)),
      field_0xA4(std::vector<unsigned int>(0)),
      field_0xC0(std::vector<unsigned int>(0)),
      field_0xDC(ECBase::ECString()),
      field_0x104(ECBase::ECString()),
      field_0x12C(ECBase::ECString()),
      field_0x154(ECBase::ECString()),
      field_0x17C(false),
      field_0x18C(0),
      field_0x19C(0),
      field_0x1AC(false),
      field_0x1BC(false),
      field_0x1CC(false),
      field_0x1DC(false),
      field_0x1F0(0)
{
 field_0x58.Set(0);
 field_0x68.Set(0);
 field_0x78.Set(0);
 field_0x18C.Set(-2);
 field_0x19C.Set(0);
 field_0x1AC.Set(false);
 {
     ContentString value(L"");
 field_0xDC.Set(value);
 } {
     ContentString value(L"");
 field_0x104.Set(value);
 } {
     ContentString value(L"");
 field_0x12C.Set(value);
 } {
     ContentString value(L"");
 field_0x154.Set(value);
 }
 field_0x17C.Set(false);
 this->field_0x1EC=0;
 field_0x1BC.Set(true);
 field_0x1CC.Set(true);
 field_0x1DC.Set(true);
 {
   ContentString name(L"ContentManager");
   SmartData::TokenManager* tm=SmartData::TokenManager::Get();
   unsigned id=Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
   tm->SetObject(id,this);
   tm->names.SetMemberName(&name.text(), id);
 }

 {
     ContentString name(L"PRCInstalledContentList");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x88);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PRCDownloadingContentList");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xA4);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PRCOffersList");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xC0);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"WalletBalance");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x18C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchasePrice");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x19C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchaseOfferId");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xDC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"EntitlementQueryActive");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1AC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchaseOfferTitle");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x104);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchaseOfferImage");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x12C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchaseOfferDescription");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x154);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"PurchaseAlreadyOwn");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x17C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"DirtyOfferCount");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x58);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"DirtyProgressCount");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x68);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"DirtyStatusCount");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x78);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"JournalOfferListVisible");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1BC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"JournalProgressListVisible");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1CC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
 {
     ContentString name(L"JournalEnabledListVisible");
     unsigned id = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1DC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name.text(), id);
 }
}

