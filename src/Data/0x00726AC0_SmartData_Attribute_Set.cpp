#include "SmartData/ObserverNotification.h"
namespace std {
template <class T> class vector {
public:
  bool operator!=(const vector &other);
  int pad[4];
};
} // namespace std

#include "Stub.h"

namespace ECBase {
template <class T> class ECDynArray {
public:
  void *operator=(void *other);
  int pad[4];
};
} // namespace ECBase

namespace GUI {
class HighlightInfo {};
} // namespace GUI

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N> class Attribute {
public:
  int unk00;
  int unk04;
  int unk08;
  ECBase::ECDynArray<GUI::HighlightInfo *> value;
  void *Set(void *value);
};
} // namespace SmartData

// FUNCTION: 0x00726AC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage,
                           SmartData::ObserverNotification>::Set(void *value) {
  if (((std::vector<unsigned int> *)((char *)this + 0xc))
          ->operator!=(*(std::vector<unsigned int> *)value)) {
    ((ECBase::ECDynArray<GUI::HighlightInfo *> *)((char *)this + 0xc))
        ->operator=(value);
    ((Stub *)((char *)this + 4))->TailCallVirtual_0xC(this);
  }
  return this;
}
