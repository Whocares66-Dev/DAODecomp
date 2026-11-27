#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

namespace Online {
typedef stdext::hash_map<ECBase::ECString, ECBase::ECString,
                         ECBase::ECHashParams<ECBase::ECString> >
    StringMap;

class NameValueMap
    : public ECBase::ECHashMap<ECBase::ECString, ECBase::ECString,
                               ECBase::ECHashParams<ECBase::ECString> > {
public:
  NameValueMap(
      ECBase::ECString name); // 0x00489200; the string is passed by value
};
} // namespace Online
template <>
ECBase::ECString &Online::StringMap::operator[](const ECBase::ECString &key);
