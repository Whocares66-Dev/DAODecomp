#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    ECBase::ECString* Get();
    void* GetTextInto(void* out);
};
}

#pragma inline_depth(0)
#pragma auto_inline(off)

// FUNCTION: 0x00696800
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString* s = Get();
    ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (((ECBase::ECString*)out)->*copy)(*s);
    return out;
}
