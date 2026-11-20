#include <algorithm>
namespace ECBase { struct ECString { int pad[7]; bool operator==(const ECString& other); }; }
// FUNCTION: 0x004C53C0 std::_Find<ECBase::ECString*,ECBase::ECString>
template ECBase::ECString* std::_Find(ECBase::ECString*, ECBase::ECString*, const ECBase::ECString&);
