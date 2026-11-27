#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#define wstring VC8WideString
#include <vector>
#undef wstring
// Candidate for 0x0048CE60 OnlineFeatures::~OnlineFeatures. Check: python
// tools/daocheck.py <this file>

// The record and observer headers each carry a partial VC8 container
// declaration.

#include "Online/DatedRecord.h"

#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#define wstring VC8WideString
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#undef wstring
namespace std {
template <> class vector<void *> {
public:
  void _Tidy() throw();
  ~vector() throw() { _Tidy(); }
  char pad[0x10];
};
template <> vector<int>::~vector();
// the exe calls the tree's destructor out of line (0x00843F00)
template <>
_Tree<_Tmap_traits<ECBase::ECString, ECBase::ECString, less<ECBase::ECString>,
                   allocator<pair<const ECBase::ECString, ECBase::ECString> >,
                   false> >::~_Tree();
template <> vector<Online::DatedRecord>::~vector();

template <class T> class deque {
public:
  ~deque();
  char pad[0x24];
};

} // namespace std

namespace SmartData {
class IAttribute;
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};

class IAttributeBase {
public:
  virtual void FindMember();
  virtual ~IAttributeBase();
};
class IAttributeObserver {
public:
  virtual ~IAttributeObserver();
};
template <class T, class A, class B, class C>
class Attribute : public IAttributeBase, public IAttributeObserver {
public:
  virtual void FindMember();
  ~Attribute();
  int pad[2];
};
class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                         ECBase::ECHashParams<unsigned int> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification> {
public:
  virtual ~SmartObject();
  char pad[0x5c - 0x2c];
};
} // namespace SmartData

namespace Fesl {
class ConnectionListener {
public:
  virtual ~ConnectionListener() {}
};
class AchievementManagerListener {
public:
  virtual ~AchievementManagerListener() {}
};
} // namespace Fesl

class DADM {
public:
  ECBase::ECString w;
  char pad[0x168 - 0x1c];
  std::deque<unsigned int> dq;
  std::vector<void *> a, b, c;
  __forceinline ~DADM() throw() {}
};

class OnlineFeatures : public Fesl::ConnectionListener,
                       public Fesl::AchievementManagerListener,
                       public SmartData::SmartObject {
public:
  virtual ~OnlineFeatures();
  void Shutdown();

private:
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a64;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a74;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a84;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a94;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aA4;
  char padB4[0xcc - 0xb4];
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aCC;
  char padDC[0xf0 - 0xdc];
  std::map<ECBase::ECString, ECBase::ECString> tree;
  char padTree[0x20];
  std::vector<void *> v11c;
  std::vector<void *> v12c;
  char pad13C[0x6b80 - 0x13c];
  std::vector<void *> v6b80;
  char pad6B90[4];
  ECBase::ECString w6b94;
  ECBase::ECString w6bb0;
  ECBase::ECString w6bcc;
  ECBase::ECString w6be8;
  ECBase::ECString w6c04;
  ECBase::ECString w6c20;
  ECBase::ECString w6c3c;
  ECBase::ECString w6c58;
  ECBase::ECString w6c74;
  std::vector<void *> v6c90;
  char pad6CA0[0x6ce8 - 0x6ca0];
  std::vector<void *> v6ce8;
  std::vector<Online::DatedRecord> v6cf8;
  char pad6D08[0x6d2c - 0x6d08];
  DADM dadm;
  char pad6EE8[8];
  std::vector<int> v6ef0;
  std::vector<void *> v6f00;
};

// FUNCTION: 0x0048CE60
OnlineFeatures::~OnlineFeatures() { Shutdown(); }
