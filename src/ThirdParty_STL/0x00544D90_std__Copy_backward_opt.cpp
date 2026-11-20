// Copies a range of 48-byte records backwards: the non-checked std::_Copy_backward_opt
// instantiated for Elem48 (the element copies as a struct of 12 ints, so the loop is rep movsd).
#include <vector>
#include <algorithm>
#include <iterator>

struct Elem48 { int d[12]; };

// FUNCTION: 0x00544D90 std::_Copy_backward_opt<?*,?*>
template Elem48* std::_Copy_backward_opt(Elem48*, Elem48*, Elem48*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
