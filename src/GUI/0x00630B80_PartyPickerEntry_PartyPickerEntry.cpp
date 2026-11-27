#define wstring VC8WideString
#include <vector>
#undef wstring
#include <LocString.h>
// These verified headers carry overlapping dependency declarations. Keep each
// dependency variant scoped to its owning header.
#define _VECTOR_
#define _HASH_MAP_
#include "Messages/Observable.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
// The binary inherits concrete implementations for these two slots (also
// declared concrete in 0x007AD310_PartyTacticEntry_PartyTacticEntry.cpp).
// Move the header's pure-specifiers onto harmless static constants so the
// declarations name those existing base implementations, without a local copy
// of IAttribute or any change to its layout or virtual slot order.
#define HasMember(arg)                                                         \
  HasMember(arg);                                                              \
  static const int HasMemberPureSpecifier
#define GetMemberId(arg)                                                       \
  GetMemberId(arg);                                                            \
  static const unsigned int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

struct CCCreature;
struct TlkString;
namespace ECBase {
class ECString;
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace SmartData {
struct PointerMemberLookup;
struct NoMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N, int Size = 0> class Attribute {
public:
  Attribute(const T &value);
  Attribute(const LocString &value);
  ~Attribute();
  int pad[Size / 4];
};

} // namespace SmartData

namespace SmartData {
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification, 0>
    : public IAttribute, public Messages::Observable {
public:
  virtual void *FindMember(unsigned int);
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember(unsigned int);
  virtual unsigned char SetMemberName(void *, unsigned int);
  virtual void *GetMemberName(unsigned int key);
  virtual void vf20();
  virtual void NotifyObservers();
  virtual void SetFromText(void *text);
  virtual void *GetTextInto(void *outText);
  virtual void *GetText(void *out);
  virtual double GetNumber();
  virtual int *GetTypeTag();
  virtual bool SetFromAttribute(void *other);
  virtual void *CreateMemberIterator();
  int unk8;
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                    ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification>
    HashPrim;

} // namespace SmartData
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public HashPrim {
public:
  SmartObject();
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject();
  int pad0[(0x58 - 0x2C) / 4];
};
} // namespace SmartData

class PartyPickerEntry : public SmartData::SmartObject {
public:
  PartyPickerEntry();
  ~PartyPickerEntry();
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification, 0x10>
      objectId;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification, 0x28>
      tag;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification, 0x10>
      state;
  SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification, 0x34>
      name;
  SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification, 0x10>
      creature;
};

unsigned int __cdecl Crc32Wide(const wchar_t *data, int length);

template <>
__declspec(noinline) SmartData::Attribute<
    unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification, 0x10>::Attribute(unsigned int const &v) {
  pad[2] = 0;
  *(unsigned int *)&pad[3] = v;
}
template <>
__declspec(noinline)
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification, 0x10>::Attribute(int const
                                                                           &v) {
  pad[2] = 0;
  *(int *)&pad[3] = v;
}
template <>
__declspec(noinline) SmartData::Attribute<
    CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification, 0x10>::Attribute(CCCreature *const &v) {
  pad[2] = 0;
  *(CCCreature **)&pad[3] = v;
}
// A member registered under its name: the name hashed, the member added, its
// name recorded. Called with a literal, so the name is a temporary bound to the
// reference (the original has no /GS buffer cookie for it).
static __forceinline void AddNamedMember(SmartData::HashPrim *self,
                                         const ECBase::ECString &name,
                                         void *member) {
  unsigned int crc = Crc32Wide(name.c_str(), name.size());
  self->AddMember(crc, member);
  self->SetMemberName((void *)&name, crc);
}
// FUNCTION: 0x00630B80
PartyPickerEntry::PartyPickerEntry()
    : objectId(0), tag(ECBase::ECString()), state(0), name(LocString()),
      creature((CCCreature *)0) {
  AddNamedMember(static_cast<SmartData::HashPrim *>(this), L"ObjectID",
                 &objectId);
  AddNamedMember(static_cast<SmartData::HashPrim *>(this), L"Tag", &tag);
  AddNamedMember(static_cast<SmartData::HashPrim *>(this), L"State", &state);
  AddNamedMember(static_cast<SmartData::HashPrim *>(this), L"Name", &name);
  AddNamedMember(static_cast<SmartData::HashPrim *>(this), L"Creature",
                 &creature);
}
