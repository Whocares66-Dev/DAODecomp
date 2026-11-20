// Candidate for 0x004AF720 ContentManager::ContentManager(const ContentManager&).

namespace Messages {
class Prim {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~Prim();
    char pad0[4];
};
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    char pad0[0x14 - 4];
};
class Base20 {
public:
    virtual ~Base20();
    char pad0[0x38 - 4];
};
}

namespace ECBase {
template<class T> class ECDynArray {};
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
class ECString {};
}
class PRCInstalledContent;
class PRCDownloadingContent;
class PRCOffer;

namespace SmartData {
class IAttribute;
class NamedMemberLookup {};
class NoMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T> struct AttrSizeOf { enum { value = 0x10 }; };
template<class T> struct AttrSizeOf<ECBase::ECDynArray<T> > { enum { value = 0x1c }; };
template<> struct AttrSizeOf<ECBase::ECString> { enum { value = 0x28 }; };

template<class T, class L, class S, class O> class Attribute {
public:
    Attribute(const void* src);
    ~Attribute();
    char pad0[AttrSizeOf<T>::value];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
template<> class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const void* src) throw();
    ~Attribute();
    char pad0[0x10];
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const void* src) throw();
    ~Attribute();
    char pad0[0x10];
};

class SmartObject : public Messages::Prim, public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Base20 {
public:
    SmartObject(const void* unused);
};
}

namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    ~vector();
    char pad0[0x10];
};
}

class ContentManager : public SmartData::SmartObject {
public:
    ContentManager(const ContentManager& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~ContentManager();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x78;
    SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x88;
    SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xA4;
    SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xC0;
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

// FUNCTION: 0x004AF720
ContentManager::ContentManager(const ContentManager& other)
    : SmartData::SmartObject(&other),
      field_0x58(&other.field_0x58),
      field_0x68(&other.field_0x68),
      field_0x78(&other.field_0x78),
      field_0x88(&other.field_0x88),
      field_0xA4(&other.field_0xA4),
      field_0xC0(&other.field_0xC0),
      field_0xDC(&other.field_0xDC),
      field_0x104(&other.field_0x104),
      field_0x12C(&other.field_0x12C),
      field_0x154(&other.field_0x154),
      field_0x17C(&other.field_0x17C),
      field_0x18C(&other.field_0x18C),
      field_0x19C(&other.field_0x19C),
      field_0x1AC(&other.field_0x1AC),
      field_0x1BC(&other.field_0x1BC),
      field_0x1CC(&other.field_0x1CC),
      field_0x1DC(&other.field_0x1DC),
      field_0x1EC(other.field_0x1EC),
      field_0x1F0(other.field_0x1F0)
{
}

