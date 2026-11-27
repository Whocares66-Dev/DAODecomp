#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
#include "ECBase/ECHashParams.h"
#include "SmartData/ObserverNotification.h"
class ECStandIn {};

bool FUN_00406C80(void *a, void *b);

namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};

} // namespace SmartData

namespace ECBase {

template <class K, class V, class P> class ECHashMap {
public:
  int pad[8];
  ECHashMap &operator=(void *other);
};
} // namespace ECBase

namespace SmartData {
template <class T, class L, class S, class N> class Attribute {
public:
  int unk00[3];
  void *Set(void *value);
};
} // namespace SmartData

// FUNCTION: 0x00413550
template <>
void *
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                                       ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Set(void *value) {
  void *m = (char *)this + 0xc;
  if (FUN_00406C80(m, value)) {
    if (m != value)
      ((ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> > *)m)
          ->operator=(value);
    ((Stub::TailCallVirtual *)((char *)this + 4))->TailCallVirtual_0xC(this);
  }
  return this;
}
