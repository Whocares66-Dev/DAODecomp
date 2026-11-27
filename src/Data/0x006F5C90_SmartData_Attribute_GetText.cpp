#include "SmartData/NoMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#define vector ObservableVector
#include "Messages/Observable.h" // verified class header (tools/adopt.py)
#undef vector
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <sstream>
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)

namespace Convert {
void Uint16ToString(unsigned short *value, ECBase::ECString *outString);
}

void Convert::Uint16ToString(unsigned short *value,
                             ECBase::ECString *outString) {
  std::wstringstream ss;
  ss << *value;
  outString->Assign(ss.str().c_str());
}

static __forceinline void FormatAttributeValue(unsigned short value,
                                               ECBase::ECString &text) {
  Convert::Uint16ToString(&value, &text);
}

namespace SmartData {

template <class T, template <class> class L, template <class> class S, class N>
class Attribute : public IAttribute, public L<T>, public S<T>, public N {
public:
  T Get() const;
  virtual ECBase::ECString GetText() const;
};
} // namespace SmartData

template <>
unsigned short
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                     SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Get() const {
  return this->value;
}

// FUNCTION: 0x006F5C90
template <>
ECBase::ECString
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                     SmartData::InternalStorage,
                     SmartData::ObserverNotification>::GetText() const {
  ECBase::ECString text;
  FormatAttributeValue(Get(), text);
  return text;
}

#include <sstream>