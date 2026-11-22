#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate the legacy dependency stand-ins supplied by Resources.h.
#define wstring ResourceHeaderWString
#define ECString ResourceHeaderECString
#define Stub ResourceHeaderStub
#include "Resources.h"  // verified class header (tools/adopt.py)
#undef Stub
#undef ECString
#undef wstring
#undef GetClassInfo
#undef RegisterClass
namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> struct ECHashMap {}; }
namespace SmartData {
 struct NamedMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int pad[0x28 / 4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual void FindMember(); virtual ~Attribute(); };
template<class L, class S, class N> class Attribute<float, L, S, N> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[0x10 / 4];
};
}


namespace Stand {
class Prim {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Prim();
    int pad[(0x8 - 4) / 4];
};
class Sec8 { public: virtual void OnNotify(void* m); int pad[(0x14 - 4) / 4]; };
class Sec1C { public: virtual void OnNotifierDestroyed(void* a); };
class Sec20 { public: virtual ~Sec20(); int pad[(0xA0 - 4) / 4]; };
}

namespace GUI {
class GUIScene : public Stand::Prim, public Stand::Sec8, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Stand::Sec20 {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* m);
};

class GUIAchievementUnlocked : public GUIScene {
public:
    GUIAchievementUnlocked(const GUIAchievementUnlocked& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUIAchievementUnlocked();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0C0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0E8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr110;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    Resources iconRes;
    bool loaded;
};
}

// FUNCTION: 0x00707A90
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const GUIAchievementUnlocked& other)
    : GUIScene(other),
      attr0C0(other.attr0C0),
      attr0E8(other.attr0E8),
      attr110(other.attr110),
      attr138(other.attr138),
      iconRes(other.iconRes)
{
    loaded = other.loaded;
}






