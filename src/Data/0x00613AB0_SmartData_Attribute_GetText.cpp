#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include <sstream>
#include "ECBase/ECString.h"

namespace std
{
template <> basic_string<wchar_t>::basic_string();
}

template <class T> class ExplicitObjectIDMemberLookup
{
};

namespace SmartData
{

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
    virtual ECBase::ECString &GetTextInto(ECBase::ECString &);
    virtual ECBase::ECString GetText();
    __declspec(noinline) T Get() const
    {
        return value;
    }
    int unk4, unk8;
    T value;
};
} // namespace SmartData

void FormatUIntToWString(const unsigned int &value, ECBase::ECString &out)
{
    std::wstringstream stream;
    stream << static_cast<long>(value);
    out.Assign(stream.str().c_str());
}

typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    ObjectIDAttribute;

// FUNCTION: 0x00613AB0
template <> ECBase::ECString ObjectIDAttribute::GetText()
{
    ECBase::ECString result;
    FormatUIntToWString(Get(), result);
    return result;
}
