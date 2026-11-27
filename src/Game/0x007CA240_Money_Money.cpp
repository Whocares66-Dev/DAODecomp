// Candidate for 0x007CA240 Money::Money.
#include "ECBase/ECString.h"

namespace std {

template <class T> class vector {
public:
  void push_back(const T &value);
};
} // namespace std

unsigned int Crc32Wide(void *data, int length);

namespace Messages {
class MessageReceiver {
public:
  virtual void *GetClassInfo();
  virtual void *Clone();
  virtual void *RegisterClass();
  virtual void RegisterMessageHandlers();
  virtual ~MessageReceiver();
  int unk4;
};

class Observer {
public:
  virtual void OnNotify(void *message);
  virtual void OnNotifierDestroyed(void *attribute);
  virtual ~Observer();
  int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
  virtual void OnNotify(void *message);
  virtual ~MessageObserver();
};
} // namespace Messages

namespace ECBase {
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace SmartData {
class IAttribute {
public:
  virtual void *FindMember(unsigned int);
  virtual ~IAttribute();
  virtual int HasMember(unsigned int);
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember(unsigned int);
  virtual unsigned char SetMemberName(void *, unsigned int);
};
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute;
template <class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
  virtual void *FindMember(unsigned int);
  virtual ~Attribute();
  virtual void AddMember(unsigned int key, void *value);
  virtual void RemoveMember(unsigned int);
  virtual unsigned char SetMemberName(void *name, unsigned int key);
};

class AttrSub {
public:
  virtual ~AttrSub();
};

class SmartAttribute
    : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                         ECBase::ECHashParams<unsigned int> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification>,
      public AttrSub {
public:
  int pad[13];
};

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
  SmartObject();
  virtual void *GetClassInfo();
  virtual void *Clone();
  virtual void *RegisterClass();
  virtual ~SmartObject();
};

// stand-in for SmartData::Attribute<int,...>: vptr + 12 bytes
template <>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
  Attribute(const int &init) throw();
  ~Attribute() throw();
  int unk04[4];
};
} // namespace SmartData

class DirtyFlaggable {
public:
  DirtyFlaggable() throw() {
    dirty = 0;
    s_registry.push_back(this);
  }
  virtual ~DirtyFlaggable();
  virtual void vf04();
  static std::vector<DirtyFlaggable *> s_registry;
  unsigned char dirty;
};

class Money : public SmartData::SmartObject, public DirtyFlaggable {
public:
  Money(int arg1);
  virtual ~Money();
  virtual void Save(void *blockRef);
  virtual void SaveEmpty(void *blockRef);
  virtual void Load(void *blockRef);

private:
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      goldStorage;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      silverStorage;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      copperStorage;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      totalStorage;
  int ownerId;
};

// The original hashes each member name through a reference to the caller's
// temporary: an inline helper called with a literal (AGENTS.md string rules; a
// named local would get a /GS buffer cookie).
static __forceinline void
RegisterNamedMember(Money *self, const ECBase::ECString &name, void *attr) {
  unsigned int h = Crc32Wide((void *)name.c_str(), name.size());
  SmartData::IAttribute *a = self;
  a->AddMember(h, attr);
  a->SetMemberName((ECBase::ECString *)&name, h);
}

// FUNCTION: 0x007CA240
Money::Money(int arg1)
    : goldStorage(0), silverStorage(0), copperStorage(0), totalStorage(0) {
  ownerId = arg1;
  ownerId = ownerId;
  RegisterNamedMember(this, L"Gold", &goldStorage);
  RegisterNamedMember(this, L"Silver", &silverStorage);
  RegisterNamedMember(this, L"Copper", &copperStorage);
  RegisterNamedMember(this, L"Total", &totalStorage);
}
