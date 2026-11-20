// Candidate for 0x0053FF10 std::_Uninit_copy<?*,?*,std::allocator<?>>. Check: python tools/daocheck.py <this file>
// Element: the Elem32 of 0x00540580 (Uninit_fill_n): its copy constructor is the compiler's, member by member.
#include <vector>
#include <memory>
struct Inner { float b; unsigned c, d; Inner(const Inner& x) { b=x.b; const unsigned* q=&x.c; unsigned* p=&c; p[0]=q[0]; p[1]=q[1]; } };
struct Elem32 { float a; Inner inner; unsigned e, f; float g, h; };

// FUNCTION: 0x0053FF10 std::_Uninit_copy<Elem32*,Elem32*>
template Elem32* std::_Uninit_copy(Elem32*, Elem32*, Elem32*, std::allocator<Elem32>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
