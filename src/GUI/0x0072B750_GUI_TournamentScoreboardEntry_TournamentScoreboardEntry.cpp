#include <windows.h>
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
// The lookup attribute inherits the concrete implementations of these slots.
#define HasMember(id)                                                          \
  HasMember(id);                                                               \
  static const int hasMemberPureMarker
#define GetMemberId(name)                                                      \
  GetMemberId(name);                                                           \
  static const int memberIdPureMarker
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct NamedMemberLookup {};
class ObserverNotification {
public:
  virtual ~ObserverNotification() {}
  int pad[13];
};
template <class T, class L, class S, class N> class Attribute;
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                    ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification>
    SmartAttribute;
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public ObserverNotification {
public:
  virtual void *FindMember(unsigned int token);
  virtual void AddMember(unsigned int key, void *value);
  virtual void RemoveMember(unsigned int key);
  virtual unsigned char SetMemberName(void *name, unsigned int key);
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
};
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
  SmartObject();
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject() {}
};

template <class T, class L, class S, class N> class Attribute {
public:
  int pad[(sizeof(T) == 1) ? 4 : 10];
  Attribute(const T &value);
  ~Attribute();
};
template <>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
  int pad[4];
  Attribute(const bool &value) throw();
  ~Attribute();
};
} // namespace SmartData

namespace GUI {
class TournamentScoreboardEntry : public SmartData::SmartObject {
public:
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field58;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field80;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field90;
  TournamentScoreboardEntry();
  virtual ~TournamentScoreboardEntry();

private:
  // Passing the name by value preserves its lifetime and the original VC8 stack
  // frame.
  __forceinline void RegisterMember(ECBase::ECString name, void *field) {
    const unsigned int key =
        Crc32Wide(const_cast<wchar_t *>(name.c_str()), name.size());
    AddMember(key, field);
    SetMemberName(&name, key);
  }
};
} // namespace GUI

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry()
    : field58(ECBase::ECString()), field80(false), field90(false) {
  RegisterMember(L"Name", &field58);
  RegisterMember(L"Defeated", &field80);
  RegisterMember(L"IsPlayer", &field90);
}
