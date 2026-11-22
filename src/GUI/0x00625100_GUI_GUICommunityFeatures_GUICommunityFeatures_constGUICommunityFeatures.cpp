#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"

// These standalone headers carry alternate declarations of the same base classes.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
// Keep ECDynArray in ECBase while isolating the legacy vector and observer declarations.
#define std ObserverVectorTypes
#define Messages StandaloneObserver
#include "Messages/Observer.h"
#undef Messages
#undef std
namespace ECBase {

template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace GUI {
struct GUIScreenshotInfo;
}

namespace SmartData {
struct IAttribute;
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct PointerMemberLookup {};
struct IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};

template<>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    ~Attribute();
};

template<>
class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    ~Attribute();
};

template<class P>
class Attribute<P*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};

template<class P>
class Attribute<ECBase::ECDynArray<P*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();

};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};

class GUICommunityFeatures : public GUIScene {
public:
    struct GUIAchievementInfo;
    struct tagFilterData;
    GUICommunityFeatures(const GUICommunityFeatures& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICommunityFeatures();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0c0;
    SmartData::Attribute<GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0e8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0f8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr108;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr144;
    SmartData::Attribute<ECBase::ECDynArray<GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr154;
    int field170;
    int field174;
    std::wstring field178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;
    std::vector<unsigned int> field1bc;
};
}

// FUNCTION: 0x00625100
GUI::GUICommunityFeatures::GUICommunityFeatures(const GUICommunityFeatures& other)
    : GUI::GUIScene(other), attr0c0(other.attr0c0), attr0e8(other.attr0e8), attr0f8(other.attr0f8),
      attr108(other.attr108), attr118(other.attr118), attr128(other.attr128), attr144(other.attr144),
      attr154(other.attr154), field170(other.field170), field174(other.field174),
      field178(other.field178), attr194(other.attr194), field1bc(other.field1bc)
{
}

