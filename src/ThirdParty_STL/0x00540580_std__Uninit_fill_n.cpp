#include <vector>
struct Inner { float b; unsigned c,d; Inner(const Inner& x) { b=x.b; unsigned* p=&c; p[0]=x.c; p[1]=x.d; } };
struct Elem32 { float a; Inner inner; unsigned e,f; float g,h; };
// FUNCTION: 0x00540580 std::_Uninit_fill_n<Elem32*,unsigned int,Elem32,std::allocator<Elem32>>
template void std::_Uninit_fill_n(Elem32*, unsigned int, const Elem32&, std::allocator<Elem32>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
