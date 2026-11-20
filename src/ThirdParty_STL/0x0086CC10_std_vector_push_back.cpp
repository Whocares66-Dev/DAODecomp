#include <memory>
namespace std {
template<> void _Uninit_fill_n<unsigned int*, unsigned int, unsigned int, allocator<unsigned int> >(unsigned int*, unsigned int, const unsigned int&, allocator<unsigned int>&, _Scalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
#include <vector>
// FUNCTION: 0x0086CC10 std::vector<unsigned int>::push_back
template class std::vector<unsigned int>;
