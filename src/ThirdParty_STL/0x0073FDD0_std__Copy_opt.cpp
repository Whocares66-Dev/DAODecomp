#include <vector>
typedef std::vector<unsigned int>::iterator UIntIterator;
// The callers pass this in ecx, two vector iterators, and a destination pointer.
// FUNCTION: 0x0073FDD0 std::vector<unsigned int>::_Ucopy
 template unsigned int* std::vector<unsigned int>::_Ucopy<UIntIterator>(UIntIterator, UIntIterator, unsigned int*);
