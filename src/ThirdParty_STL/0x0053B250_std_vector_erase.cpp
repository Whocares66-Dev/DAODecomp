#include <vector>
template<> void std::vector<void*>::_Tidy();
namespace ECBase {
class ECString;
template<class T> class ECDynArray : public std::vector<void*> {};
}
// FUNCTION: 0x0053B250 std::vector<ECBase::ECDynArray<ECBase::ECString> >::erase
template class std::vector<ECBase::ECDynArray<ECBase::ECString> >;
