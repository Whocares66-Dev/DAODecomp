#include <algorithm>
namespace EC { namespace Cutscene { class Actor { public:
struct BlendGadRecord {
 float a; int b,c,d; struct Inner { float e,f,g,h; bool i; Inner& operator=(const Inner& x) { e=x.e;f=x.f;g=x.g;h=x.h;i=x.i;return *this; } } inner;
 BlendGadRecord& operator=(const BlendGadRecord& x) { if(this) { a=x.a;b=x.b;c=x.c;d=x.d;inner=x.inner; } return *this; }
}; }; } }
typedef EC::Cutscene::Actor::BlendGadRecord T;
// FUNCTION: 0x007D0140 std::_Copy_opt
template T* std::_Copy_opt(T*, T*, T*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

