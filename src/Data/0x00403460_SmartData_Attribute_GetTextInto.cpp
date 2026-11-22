#include "ECBase/ECString.h"

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x00403460
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    std::wstring* p = (std::wstring*)((Stub*)this)->GetAddress_0xC();
    std::wstring& (std::wstring::*copy)(const std::wstring&) = &std::wstring::operator=;
    (((std::wstring*)out)->*copy)(*p);
    return out;
}
