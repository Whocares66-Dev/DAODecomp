// Candidate for 0x004AF900 ContentManager::~ContentManager. Check: python tools/daocheck.py <this file>

#include "ECBase/ECString.h"
#undef RegisterClass
#include "Messages/MessageObserver.h"
// These independently verified headers contain alternate declarations of the
// message bases (and Observer.h has its own vector). Keep them isolated from
// the consolidated MessageObserver declaration and the standard library.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}

class PRCOffer;
class PRCDownloadingContent;
class PRCInstalledContent;

namespace ECBase {
using ObserverHeader::ECBase::ECDynArray;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NoMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    ECBase::ECDynArray<void*>* GetAddress_0xC();
    ~Attribute();
};

class IAttribute;
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrBase2 {
public:
    virtual ~AttrBase2();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase2 {
public:
    virtual ~SmartObject();
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIdxInst;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIdxDL;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIdxOffer;

class ContentManager : public SmartData::SmartObject {
public:
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    AttrInt field_0x58;
    char pad_58[12];
    AttrInt field_0x68;
    char pad_68[12];
    AttrInt field_0x78;
    char pad_78[12];
    AttrIdxInst field_0x88;
    char pad_88[0x18];
    AttrIdxDL field_0xA4;
    char pad_A4[0x18];
    AttrIdxOffer field_0xC0;
    char pad_C0[0x18];
    AttrStr field_0xDC;
    char pad_DC[0x24];
    AttrStr field_0x104;
    char pad_104[0x24];
    AttrStr field_0x12C;
    char pad_12C[0x24];
    AttrStr field_0x154;
    char pad_154[0x24];
    AttrBool field_0x17C;
    char pad_17C[12];
    AttrInt field_0x18C;
    char pad_18C[12];
    AttrInt field_0x19C;
    char pad_19C[12];
    AttrBool field_0x1AC;
    char pad_1AC[12];
    AttrBool field_0x1BC;
    char pad_1BC[12];
    AttrBool field_0x1CC;
    char pad_1CC[12];
    AttrBool field_0x1DC;
    char pad1[16];
    ObserverHeader::std::vector<void*> field_0x1F0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~ContentManager();
};

// FUNCTION: 0x004AF900
ContentManager::~ContentManager()
{
    field_0x88.GetAddress_0xC()->Clear(false);
    field_0x88.unk9();
    field_0xA4.GetAddress_0xC()->Clear(false);
    field_0xA4.unk9();
    field_0xC0.GetAddress_0xC()->Clear(false);
    field_0xC0.unk9();
}
