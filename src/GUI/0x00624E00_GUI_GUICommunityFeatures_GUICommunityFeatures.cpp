#include "SmartData/ObserverNotification.h"
#define throw(spec)
#include "ECBase/ECString.h"
#include <vector>
#undef throw
namespace std {
template<> __declspec(noinline) void vector<unsigned int>::_Tidy() throw();
template<> __forceinline vector<unsigned int>::~vector() { _Tidy(); }
}
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// Standalone messaging headers describe incompatible versions of the bases.
#include "Messages/MessageReceiver.h"
#define Clear DestroyAll
#include "Messages/Observer.h"
#undef Clear
#include "Messages/Private/ObserverArray.h"

namespace ECBase {
struct unk_ptr;
template<class K> class ECHashParams;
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(int flag);
    int pad[0xc / 4];
    Attribute(const Attribute& other) throw();
    ~Attribute();
    P* Get();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    ~Attribute();
    void* GetAddress_0xC();
};

template<class P>
class Attribute<ECBase::ECDynArray<P*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    ~Attribute();
    void* GetAddress_0xC();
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    struct GUIAchievementInfo {
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual ~GUIAchievementInfo();
    };
    struct tagFilterData;
    GUICommunityFeatures(const GUICommunityFeatures& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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

typedef char scene_size_check[sizeof(GUI::GUIScene) == 0xC0 ? 1 : -1];
typedef char observer_size_check[sizeof(Messages::MessageObserver) == 0x1C ? 1 : -1];
#pragma inline_depth(0)
// FUNCTION: 0x00624E00
GUI::GUICommunityFeatures::~GUICommunityFeatures()
{
    if (attr0e8.Get()) {
        GUIAchievementInfo* p = attr0e8.Get();
        if (p) {
            delete p;
        }
        attr0e8.vf21(0);
    }
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)attr128.GetAddress_0xC())->DestroyAll(false);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)attr154.GetAddress_0xC())->DestroyAll(false);
}




