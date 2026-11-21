#include <vector>
#include <algorithm>
namespace ECBase { class ECString { char data[28]; public: bool operator==(const ECString&); }; }
typedef std::vector<ECBase::ECString>::iterator Iter;
// FUNCTION: 0x004ABE60 std::_Equal
template bool __cdecl std::_Equal(ECBase::ECString*, ECBase::ECString*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
