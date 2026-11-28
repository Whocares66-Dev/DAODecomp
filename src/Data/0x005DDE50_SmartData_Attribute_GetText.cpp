#include "ECBase/ECString.h"
#include "LocString.h"
#include "SmartData/ObserverNotification.h"

class TlkString
{
};
namespace SmartData
{
class NoMemberLookup
{
};
class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    T *Get();
    ECBase::ECString GetText();
};
} // namespace SmartData
// FUNCTION: 0x005DDE50
template <>
ECBase::ECString SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    result = *reinterpret_cast<LocString *>(Get())->GetText();
    return result;
}
