#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    std::wstring* Get();
    void* GetTextInto(void* out);
};
}

#pragma inline_depth(0)
#pragma auto_inline(off)

// FUNCTION: 0x00696800
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    std::wstring* s = Get();
    std::wstring& (std::wstring::*copy)(const std::wstring&) = &std::wstring::operator=;
    (((std::wstring*)out)->*copy)(*s);
    return out;
}
