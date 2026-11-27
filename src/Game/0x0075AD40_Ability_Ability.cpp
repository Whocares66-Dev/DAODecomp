#include "ECBase/ECString.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h" // verified class header (tools/adopt.py)

struct TlkString {
  int v;
};

namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
  virtual ~MessageObserver();
  virtual void OnNotify(void *);
};
} // namespace Messages

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct PointerMemberLookup {};

struct NamedMemberLookup {};

class IAttribute {
public:
  virtual void FindMember();
  virtual ~IAttribute();
  virtual void HasMember();
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember(unsigned int);
  virtual unsigned char SetMemberName(void *, unsigned int);
};
class ObserverNotification {
public:
  virtual ~ObserverNotification();
};
template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
  int unk8;
  T value;
  Attribute(const T &v) throw();
  virtual ~Attribute();
};
template <>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage,
                ObserverNotification> {
public:
  int data[10];
  Attribute(const ECBase::ECString &v);
  ~Attribute();
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public ObserverNotification {
public:
  int pad[13];
  virtual void FindMember();
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember(unsigned int);
  virtual unsigned char SetMemberName(void *, unsigned int);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                    ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification>
    NamedAttribute;

class SmartObject : public Messages::MessageObserver, public NamedAttribute {
public:
  SmartObject();
  virtual ~SmartObject();
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageReceiver *Clone();
  virtual int RegisterClass();
};
} // namespace SmartData

unsigned int Crc32Wide(void *data, int length);

class Ability : public SmartData::SmartObject {
public:
  Ability();
  virtual ~Ability();
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m058;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m068;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m078;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m088;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m098;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0A8;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0D0;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0F8;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m108;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m118;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m128;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m138;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m148;
  SmartData::Attribute<Ability *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m158;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m168;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m178;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m188;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m198;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1A8;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1B8;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1C8;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1D8;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1E8;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1F8;
};

template <>
__declspec(noinline) SmartData::Attribute<
    int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const int &v) throw() {
  value = v;
  unk8 = 0;
}

// The original hashes each member name through a reference to the caller's
// temporary: an inline helper called with a literal (AGENTS.md string rules; a
// named local would get a /GS buffer cookie).
static __forceinline void
RegisterNamedMember(Ability *self, const ECBase::ECString &name, void *attr) {
  unsigned int h = Crc32Wide((void *)name.c_str(), name.size());
  SmartData::NamedAttribute *ia = self;
  ia->AddMember(h, attr);
  ia->SetMemberName((ECBase::ECString *)&name, h);
}

// FUNCTION: 0x0075AD40
Ability::Ability()
    : m058(0u), m068(0u), m078(0u), m088(0u), m098(false),
      m0A8(ECBase::ECString()), m0D0(ECBase::ECString()), m0F8(0u), m108(0u),
      m118(0.0f), m128(0.0f), m138(0.0f), m148(0.0f), m158((Ability *)0),
      m168(-1), m178(0), m188(-1), m198(-1), m1A8(0), m1B8(-1), m1C8(-1),
      m1D8(-1), m1E8(-1), m1F8(0) {
  RegisterNamedMember(this, L"ID", &m058);
  RegisterNamedMember(this, L"AbilityType", &m068);
  RegisterNamedMember(this, L"UseType", &m078);
  RegisterNamedMember(this, L"ShowInChargen", &m088);
  RegisterNamedMember(this, L"RequiresCombatTraining", &m098);
  RegisterNamedMember(this, L"Name", &m0A8);
  RegisterNamedMember(this, L"Icon", &m0D0);
  RegisterNamedMember(this, L"Conditions", &m0F8);
  RegisterNamedMember(this, L"ConditionMode", &m108);
  RegisterNamedMember(this, L"Cooldown", &m118);
  RegisterNamedMember(this, L"Cost", &m128);
  RegisterNamedMember(this, L"CostUpkeep", &m138);
  RegisterNamedMember(this, L"CostPerHit", &m148);
  RegisterNamedMember(this, L"PrereqAbility", &m158);
  RegisterNamedMember(this, L"PrereqAbilityID", &m168);
  RegisterNamedMember(this, L"PrereqLevel", &m178);
  RegisterNamedMember(this, L"PrereqAttributeID", &m188);
  RegisterNamedMember(this, L"PrereqAttributeValue", &m198);
  RegisterNamedMember(this, L"Speed", &m1A8);
  RegisterNamedMember(this, L"GUIType", &m1B8);
  RegisterNamedMember(this, L"NameStrRef", &m1C8);
  if (false) {
    ECBase::ECString(L"unused");
  }
  RegisterNamedMember(this, L"DescStrRef", &m1D8);
  RegisterNamedMember(this, L"TooltipStrRef", &m1E8);
  RegisterNamedMember(this, L"Rank", &m1F8);
}
