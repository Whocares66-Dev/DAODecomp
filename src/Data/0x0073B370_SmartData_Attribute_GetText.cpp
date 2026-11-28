#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "SmartData/ObserverNotification.h"
namespace String
{
void FromFloat(float *value, ECBase::ECString *textOut);
}
namespace SmartData
{
class NoMemberLookup
{
};
class CustomStorage
{
  public:
    virtual float vf00();
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    char pad0[0xc];
    CustomStorage *storage;
    T Get();
    ECBase::ECString GetText();
};
} // namespace SmartData
// FUNCTION: 0x0073B370
template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    char buffer[8];
    *buffer = 0;
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}
