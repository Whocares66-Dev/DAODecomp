namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    __forceinline ~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
    int pad0[4];
};
class wstring {
public:
    wstring(); wstring(const wchar_t*); ~wstring();
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned len, cap;
    __forceinline const wchar_t* c_str() const { if (cap >= 8) return ptr; return buf; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: __forceinline ECDynArray(unsigned n) : std::vector<T>(n) {}
};
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
class ECString : public std::wstring {
public:
    __forceinline ECString() : std::wstring() {}
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
};
}
namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass();
    virtual void RegisterMessageHandlers(); virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public: virtual void OnNotify(void*);
};
class Observable {
public:
    virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*);
    int observers;
};
}
class PRCInstalledContent; class PRCDownloadingContent; class PRCOffer;
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {}; class ObserverNotification {};
class IAttribute {
public:
    virtual void* FindMember(unsigned); virtual ~IAttribute(); virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*); virtual void* GetMemberName(unsigned);
    virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*);
    virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber();
    virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48();
    virtual void* GetOwner(); virtual void RefreshData();
};
template<class T> struct AttrSizeOf { enum { value=16 }; };
template<class T> struct AttrSizeOf<ECBase::ECDynArray<T> > { enum { value=28 }; };
template<> struct AttrSizeOf<ECBase::ECString> { enum { value=40 }; };
template<class T,class L,class S,class O> class Attribute : public IAttribute {
public:
    Attribute(const std::vector<unsigned int>&); Attribute(const std::wstring&); ~Attribute();
    virtual void Set(const std::wstring&);
    int pad0[(AttrSizeOf<T>::value-4)/4];
};
template<class L,class S,class O> class Attribute<int,L,S,O> : public IAttribute {
public: Attribute(const int&) throw(); ~Attribute(); virtual void Set(int); int pad0[3];
};
template<class L,class S,class O> class Attribute<bool,L,S,O> : public IAttribute {
public: Attribute(const bool&) throw(); ~Attribute(); virtual void Set(bool); int pad0[3];
};
typedef Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> AttrMap;
// The map attribute's notification interface follows its IAttribute at +4.
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned); virtual ~Attribute();
    virtual void AddMember(unsigned,void*); virtual unsigned char SetMemberName(void*,unsigned);
    virtual void RemoveMember(unsigned); virtual void* GetMemberName(unsigned); virtual void SetFromText(void*); virtual void* CreateMemberIterator();
    int unkC[12];
};
class SmartObject : public Messages::MessageObserver, public AttrMap {
public:
    SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass();
    virtual ~SmartObject(); virtual void* GetOwner();
};
class TokenManager {
public:
    static TokenManager* Get(); void SetObject(unsigned,SmartObject*);
    int unk0; AttrMap names;
};
}
unsigned __cdecl Crc32Wide(const void*,int);
class ContentManager : public SmartData::SmartObject {
public:
    ContentManager(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass();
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

// FUNCTION: 0x004AE9B0
ContentManager::ContentManager()
    : SmartData::SmartObject(),
      field_0x58(0),
      field_0x68(0),
      field_0x78(0),
      field_0x88(std::vector<unsigned int>(0)),
      field_0xA4(std::vector<unsigned int>(0)),
      field_0xC0(std::vector<unsigned int>(0)),
      field_0xDC(std::wstring()),
      field_0x104(std::wstring()),
      field_0x12C(std::wstring()),
      field_0x154(std::wstring()),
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
     std::wstring value(L"");
 field_0xDC.Set(value);
 } {
     std::wstring value(L"");
 field_0x104.Set(value);
 } {
     std::wstring value(L"");
 field_0x12C.Set(value);
 } {
     std::wstring value(L"");
 field_0x154.Set(value);
 }
 field_0x17C.Set(false);
 this->field_0x1EC=0;
 field_0x1BC.Set(true);
 field_0x1CC.Set(true);
 field_0x1DC.Set(true);
 {
   std::wstring name(L"ContentManager");
   SmartData::TokenManager* tm=SmartData::TokenManager::Get();
   unsigned id=Crc32Wide(name.c_str(), name.len);
   tm->SetObject(id,this);
   tm->names.SetMemberName(&name, id);
 }

 {
     std::wstring name(L"PRCInstalledContentList");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x88);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PRCDownloadingContentList");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xA4);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PRCOffersList");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xC0);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"WalletBalance");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x18C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchasePrice");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x19C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchaseOfferId");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0xDC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"EntitlementQueryActive");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1AC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchaseOfferTitle");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x104);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchaseOfferImage");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x12C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchaseOfferDescription");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x154);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"PurchaseAlreadyOwn");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x17C);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"DirtyOfferCount");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x58);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"DirtyProgressCount");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x68);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"DirtyStatusCount");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x78);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"JournalOfferListVisible");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1BC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"JournalProgressListVisible");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1CC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
 {
     std::wstring name(L"JournalEnabledListVisible");
     unsigned id = Crc32Wide(name.c_str(), name.len);
     static_cast<SmartData::AttrMap*>(this)->AddMember(id, &field_0x1DC);
     static_cast<SmartData::AttrMap*>(this)->SetMemberName(&name, id);
 }
}

