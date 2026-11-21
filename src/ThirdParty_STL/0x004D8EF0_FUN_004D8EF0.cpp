#include <vector>
template<> void std::vector<void*>::_Tidy() throw();
// FUNCTION: 0x004D8EF0 std::vector<std::vector<void*> >::resize
template class std::vector<std::vector<void*> >;
