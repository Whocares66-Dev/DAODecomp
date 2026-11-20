#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace Renderer {
struct ShaderParameter {
    std::wstring name;
    struct Data { int a,b,c,d,e,f,g; bool h; int i; Data& operator=(const Data& x) { a=x.a; b=x.b; c=x.c; d=x.d; e=x.e; f=x.f; g=x.g; h=x.h; i=x.i; return *this; } } data;
};
}
// FUNCTION: 0x004596B0 std::_Copy_opt
template Renderer::ShaderParameter* std::_Copy_opt(Renderer::ShaderParameter*, Renderer::ShaderParameter*, Renderer::ShaderParameter*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

