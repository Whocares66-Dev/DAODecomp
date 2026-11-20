// Candidate for 0x007CEAE0 std::_Vector_const_iterator<Elem>::operator*. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <vector>
struct Elem { int a; };                               // element: a struct, so operator* returns a reference (no load)
// FUNCTION: 0x007CEAE0 std::_Vector_const_iterator<Elem>::operator*
template class std::_Vector_const_iterator<Elem, std::allocator<Elem> >;     // explicit instantiation compiles every member
