#include <algorithm>
#include <new>
namespace std { class wstring { int pad[7]; public: wstring& operator=(const wstring&); }; }
namespace Math { struct VectorUA4f { VectorUA4f(const VectorUA4f&) throw(); float v[4]; }; }
struct Rec4C { std::wstring name; std::wstring other; int unk38; Math::VectorUA4f vec; __forceinline Rec4C& operator=(const Rec4C& o) { name=o.name; other=o.other; unk38=o.unk38; Math::VectorUA4f* p=&vec; __assume(p != 0); ::new (p) Math::VectorUA4f(o.vec); return *this; } };
// FUNCTION: 0x007B1D30 std::_Copy_backward_opt<Rec4C*,Rec4C*,std::random_access_iterator_tag>
template Rec4C* std::_Copy_backward_opt<Rec4C*, Rec4C*, std::random_access_iterator_tag>(Rec4C*, Rec4C*, Rec4C*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
