// Candidate for 0x0048EC80 OnlineFeatures::OnlineFeatures(const OnlineFeatures&).

#include "ECBase/ECString.h"
#undef RegisterClass
namespace std {
template<> vector<unsigned int>::vector(const vector<unsigned int>&);
template<> vector<unsigned int>::~vector();
}
#include "Messages/MessageObserver.h"
// The standalone receiver header describes a separate, incompatible revision.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}

struct OnlineRec84;
namespace Online {
class DatedRecord;
class TextTable {
public:
    TextTable(const TextTable& other);
    ~TextTable();
    char pad[0x2c];
};
}
class OnlineFeaturesAchievement;
namespace std {
template<> vector<OnlineRec84>::vector(const vector<OnlineRec84>&);
template<> vector<OnlineRec84>::~vector();
template<> vector<Online::DatedRecord>::vector(const vector<Online::DatedRecord>&);
template<> vector<Online::DatedRecord>::~vector();
template<> vector<OnlineFeaturesAchievement>::vector(const vector<OnlineFeaturesAchievement>&);
template<> vector<OnlineFeaturesAchievement>::~vector();
}

class DADM {
public:
    DADM(const DADM& other);
    ~DADM();
    char pad[0x1bc];
};
class LockerManager;
class ContentManager;
class HttpManager;
namespace Gff4 { class File; }

namespace Fesl {
class ConnectionListener {
public:
    virtual ~ConnectionListener();
};
class AchievementManagerListener {
public:
    virtual ~AchievementManagerListener();
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
class AttrB {
public:
    virtual void vfB();
    char pad[0x38 - 4];
};
class AttrBase : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
};
class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    SmartObject(const SmartObject* other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual ~SmartObject();
};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T> struct AttributeSize { enum { value = 0x28 }; };
template<> struct AttributeSize<bool> { enum { value = 0x10 }; };
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& src);
    ~Attribute();
    char storage[AttributeSize<T>::value];
};
template<class L, class S, class N> class Attribute<bool, L, S, N> {
public:
    Attribute(const Attribute& src) throw();
    ~Attribute();
    char storage[0x10];
};
}

struct Blob140 { char d[0x6a40]; };
struct Blob6CA0 { unsigned int d[0x10]; };

class OnlineFeatures : public Fesl::ConnectionListener, public Fesl::AchievementManagerListener, public SmartData::SmartObject {
public:
    OnlineFeatures(const OnlineFeatures* other);
    virtual void* RegisterClass();
private:
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    char pad63;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr64;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr84;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr94;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrA4;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;
    unsigned char unkDC;
    unsigned char unkDD;
    unsigned char unkDE;
    unsigned char unkDF;
    unsigned char unkE0;
    unsigned char unkE1;
    unsigned char unkE2;
    unsigned char unkE3;
    unsigned char unkE4;
    unsigned char unkE5;
    unsigned char unkE6;
    char padE7;
    unsigned int unkE8;
    unsigned char unkEC;
    unsigned char unkED;
    char padEE[2];
    Online::TextTable textTable;
    std::vector<unsigned int> vec11C;
    std::vector<unsigned int> vec12C;
    unsigned char unk13C;
    char pad13D[3];
    Blob140 blob140;
    std::vector<unsigned int> vec6B80;
    unsigned char unk6B90;
    std::wstring str6B94;
    std::wstring str6BB0;
    std::wstring str6BCC;
    std::wstring str6BE8;
    std::wstring str6C04;
    std::wstring str6C20;
    std::wstring str6C3C;
    std::wstring str6C58;
    std::wstring str6C74;
    std::vector<unsigned int> vec6C90;
    Blob6CA0 blob6CA0;
    unsigned int unk6CE0;
    unsigned int unk6CE4;
    std::vector<OnlineRec84> vec6CE8;
    std::vector<Online::DatedRecord> vec6CF8;
    unsigned char unk6D08;
    unsigned int unk6D0C;
    unsigned int unk6D10;
    unsigned int unk6D14;
    LockerManager* lockerManager;
    void* offerMgr;
    ContentManager* contentManager;
    unsigned int unk6D24;
    HttpManager* httpManager;
    DADM dadm;
    unsigned int unk6EE8;
    unsigned char unk6EEC;
    std::vector<OnlineFeaturesAchievement> vec6EF0;
    std::vector<unsigned int> vec6F00;
    Gff4::File* file6F10;
};

// FUNCTION: 0x0048EC80
OnlineFeatures::OnlineFeatures(const OnlineFeatures* other)
    : SmartData::SmartObject(other),
      unk60(other->unk60), unk61(other->unk61), unk62(other->unk62),
      attr64(other->attr64), attr74(other->attr74), attr84(other->attr84), attr94(other->attr94),
      attrA4(other->attrA4), attrCC(other->attrCC),
      unkDC(other->unkDC), unkDD(other->unkDD), unkDE(other->unkDE), unkDF(other->unkDF),
      unkE0(other->unkE0), unkE1(other->unkE1), unkE2(other->unkE2), unkE3(other->unkE3),
      unkE4(other->unkE4), unkE5(other->unkE5), unkE6(other->unkE6),
      unkE8(other->unkE8), unkEC(other->unkEC), unkED(other->unkED),
      textTable(other->textTable),
      vec11C(other->vec11C), vec12C(other->vec12C),
      unk13C(other->unk13C),
      blob140(other->blob140),
      vec6B80(other->vec6B80),
      unk6B90(other->unk6B90),
      str6B94(other->str6B94), str6BB0(other->str6BB0), str6BCC(other->str6BCC), str6BE8(other->str6BE8),
      str6C04(other->str6C04), str6C20(other->str6C20), str6C3C(other->str6C3C), str6C58(other->str6C58),
      str6C74(other->str6C74),
      vec6C90(other->vec6C90),
      blob6CA0(other->blob6CA0),
      unk6CE0(other->unk6CE0), unk6CE4(other->unk6CE4),
      vec6CE8(other->vec6CE8), vec6CF8(other->vec6CF8),
      unk6D08(other->unk6D08), unk6D0C(other->unk6D0C), unk6D10(other->unk6D10), unk6D14(other->unk6D14),
      lockerManager(other->lockerManager), offerMgr(other->offerMgr),
      contentManager(other->contentManager), unk6D24(other->unk6D24),
      httpManager(other->httpManager),
      dadm(other->dadm),
      unk6EE8(other->unk6EE8), unk6EEC(other->unk6EEC),
      vec6EF0(other->vec6EF0), vec6F00(other->vec6F00),
      file6F10(other->file6F10)
{
}




