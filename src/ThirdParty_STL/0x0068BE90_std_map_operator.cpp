#include <crtdefs.h>
#undef _CRT_PACKING
#define _CRT_PACKING 4
#include <vector>
template<> std::vector<unsigned int>::vector(size_type);
template<> std::vector<unsigned int>::vector(const std::vector<unsigned int>&);
template<> void std::vector<unsigned int>::_Tidy() throw();
#include <functional>
template<> inline bool std::less<unsigned __int64>::operator()(const unsigned __int64& a, const unsigned __int64& b) const {
 const unsigned* x = reinterpret_cast<const unsigned*>(&a);
 const unsigned* y = reinterpret_cast<const unsigned*>(&b);
 return x[1] < y[1] || (x[1] == y[1] && x[0] < y[0]);
}
#define mapped_type() mapped_type(0u)
#include <map>
#undef mapped_type
// FUNCTION: 0x0068BE90 std::map<unsigned __int64,std::vector<unsigned int> >::operator[]
template class std::map<unsigned __int64, std::vector<unsigned int> >;
