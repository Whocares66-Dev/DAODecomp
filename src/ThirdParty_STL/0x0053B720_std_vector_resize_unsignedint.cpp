#pragma inline_depth(0)
#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n = 0);
};
}
// FUNCTION: 0x0053B720 std::vector<ECBase::ECDynArray<unsigned int> >::resize
template class std::vector<ECBase::ECDynArray<unsigned int> >;
