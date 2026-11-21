#pragma inline_depth(0)
#include <vector>
namespace ECBase {
template<class T> class vector : public std::vector<T> {
public:
    vector(unsigned int n = 0);
};
}
// FUNCTION: 0x005E7D80 std::vector<ECBase::vector<unsigned int> >::resize
template class std::vector<ECBase::vector<unsigned int> >;
