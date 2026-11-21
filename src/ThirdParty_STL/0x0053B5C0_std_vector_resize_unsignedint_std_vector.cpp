#include <vector>
template<> void std::vector<void*>::_Tidy() throw();
// FUNCTION: 0x0053B5C0 std::vector<std::vector<void*> >::resize
template class std::vector<std::vector<void*> >;
