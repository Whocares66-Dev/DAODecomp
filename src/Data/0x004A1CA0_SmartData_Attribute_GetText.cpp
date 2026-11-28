#include "ECBase/ECString.h"
#include <sstream>
#include "SmartData/ObserverNotification.h"
class AbilityInstance;
namespace SmartData
{
class PointerMemberLookup
{
};
class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual ECBase::ECString GetText();
    __declspec(noinline) T Get() const
    {
        return value;
    }
    int unk4, unk8;
    T value;
};
} // namespace SmartData
void IntegerToECString(int value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}
// FUNCTION: 0x004A1CA0
template <>
ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

#include <sstream>