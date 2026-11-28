#include "ECBase/ECString.h"
#include <sstream>
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)

void __cdecl FormatBoolToWString(const bool &value, ECBase::ECString &out)
{
    std::wstringstream stream;
    stream << static_cast<long>(value);
    out.Assign(stream.str().c_str());
}

namespace SmartData
{

template <class T> class NoMemberLookup;
template <class T> class InternalStorage;
class ObserverNotification;

template <class T, template <class> class L, template <class> class S, class N> class Attribute : public IAttribute
{
  public:
    __declspec(noinline) T Get() const
    {
        return value;
    }
    virtual ECBase::ECString GetText();

  private:
    int unk4, unk8;
    T value;
};
} // namespace SmartData

// FUNCTION: 0x00489CB0
template <>
ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    FormatBoolToWString(Get(), result);
    return result;
}

#include <sstream>