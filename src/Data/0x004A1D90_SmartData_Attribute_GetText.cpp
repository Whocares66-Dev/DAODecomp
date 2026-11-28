#include "SmartData/ObserverNotification.h"
#include <xstring>
#include "ECBase/ECString.h"

#include <sstream>
namespace SmartData
{
template <class T> class NoMemberLookup;
template <class T> class InternalStorage;
template <class T> void ValueToString(T *, ECBase::ECString *);

template <> void ValueToString<short>(short *value, ECBase::ECString *result)
{
    std::wstringstream stream;
    stream << *value;
    result->Assign(stream.str().c_str());
}

__forceinline void ValueToString(short value, ECBase::ECString *result)
{
    ValueToString(&value, result);
}

template <class T, template <class> class L, template <class> class S, class N> class Attribute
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
typedef Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> ShortAttribute;
} // namespace SmartData
// FUNCTION: 0x004A1D90
template <> ECBase::ECString SmartData::ShortAttribute::GetText()
{
    ECBase::ECString result;
    ValueToString(Get(), &result);
    return result;
}
