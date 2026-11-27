// Candidate for 0x006CBC20 GUI::GUITooltips::~GUITooltips

// Recovered dependency headers expose overlapping legacy declarations.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECString.h"
#include "SmartData/ObserverNotification.h"
#undef GetClassInfo
#undef RegisterClass
namespace ECBase {
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
class TlkString {
public:
  int u;
};

namespace SmartData {
class NoMemberLookup {
public:
  int unused;
};
class NamedMemberLookup {
public:
  int unused;
};
class InternalStorage {
public:
  int unused;
};

template <class T, class L, class S, class N> class Attribute {
public:
  ~Attribute();
  char pad[0x10];
};

template <class L, class S, class N> class Attribute<TlkString, L, S, N> {
public:
  ~Attribute();
  char pad[0x34];
};

template <class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
  ~Attribute();
  char pad[0x28];
};
} // namespace SmartData

namespace SmartData {
class IAttribute;
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
  virtual void FindMember();
  virtual ~Attribute();
};
} // namespace SmartData
namespace SmartData {
typedef Messages::Observable AttrBaseB;
class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                         ECBase::ECHashParams<unsigned int> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification>,
      public AttrBaseB {
public:
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject();
  char pad[0xc0 - 0x28];
};
} // namespace SmartData

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~GUIScene();
  virtual void OnNotify(void *message);
};
class GUITooltips : public GUIScene {
public:
  virtual ~GUITooltips();
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      unkC0, unkE8, unk110;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      unk138, unk148, unk158;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      unk168, unk178, unk188, unk198, unk1A8, unk1B8;
};
} // namespace GUI
// FUNCTION: 0x007252B0
GUI::GUITooltips::~GUITooltips() {}
