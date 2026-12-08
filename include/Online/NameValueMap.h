#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

namespace Online
{
typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StringMap;
// The XML attribute and HTTP parameter map: ECHashMap<ECString, ECString> (constructor 0x00489200, destructor
// 0x004847A0).
typedef ECBase::ECHashMap<ECBase::ECString, ECBase::ECString> NameValueMap;
} // namespace Online
