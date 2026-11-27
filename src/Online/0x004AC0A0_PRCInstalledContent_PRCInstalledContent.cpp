
// best attempt, score 4 (0 = match), matched before an upstream rename: only
// names need updating Standalone headers publish alternate base declarations;
// keep them separate from the complete hierarchy supplied by MessageObserver.h.
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
namespace ECBase {
class ECString;
template <class T> class ECDynArray;
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
class IAttribute;

template <class T, class A, class B, class C> class Attribute {
public:
  ~Attribute();
  int pad[4];
};
} // namespace SmartData

namespace SmartData {
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
  virtual void *FindMember();
  virtual ~Attribute();
};

class AttrBase2 {
public:
  virtual ~AttrBase2();
};

class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                         ECBase::ECHashParams<unsigned int> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification>,
      public AttrBase2 {
public:
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject();
  virtual void *GetOwner();
};
} // namespace SmartData

class PRCContent : public SmartData::SmartObject {
public:
  virtual ~PRCContent();
  char pad0[0x58 - 0x24];
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a58;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a68;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a78;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a88;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a98;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aA8;
};

class PRCInstalledContent : public PRCContent {
public:
  virtual ~PRCInstalledContent();
  char pad1[0xD0 - 0xB8];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aD0;
  char pad2[0xF8 - 0xE0];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aF8;
  char pad3[0x120 - 0x108];
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a120;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a130;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a140;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a150;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a160;
  char pad4[0x188 - 0x170];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a188;
  char pad5[0x1B0 - 0x198];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1B0;
  char pad6[0x1D8 - 0x1C0];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1D8;
  char pad7[0x200 - 0x1E8];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a200;
  char pad8[0x228 - 0x210];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a228;
  char pad9[0x250 - 0x238];
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a250;
  char padA[0x278 - 0x260];
  SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a278;
  char padB[0x294 - 0x288];
  SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a294;
  char padC[0x2B0 - 0x2A4];
  SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2B0;
  char padD[0x2CC - 0x2C0];
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2CC;
};

// FUNCTION: 0x004AC0A0
PRCInstalledContent::~PRCInstalledContent() {}
