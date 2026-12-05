#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

namespace Online
{
typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StringMap;
typedef ECBase::ECHashMap<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > NameValueMapBase;

} // namespace Online

template __forceinline Online::NameValueMapBase::~ECHashMap();

namespace Online
{
class NameValueMap : public NameValueMapBase
{
  public:
#ifdef DAO_FORCEINLINE_NAMEVALUEMAP_DTOR
    __forceinline ~NameValueMap()
    {
    }
#else
    inline ~NameValueMap()
    {
    }
#endif
    NameValueMap(ECBase::ECString name); // 0x00489200; the string is passed by value
};
} // namespace Online
