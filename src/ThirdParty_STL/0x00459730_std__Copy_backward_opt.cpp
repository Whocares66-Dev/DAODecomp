#include <string>
#include <algorithm>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace Renderer { struct ShaderParameter { std::wstring name; int unk1C,unk20,unk24,unk28,unk2C,unk30,unk34; unsigned char unk38; int unk3C; __forceinline ShaderParameter& operator=(const ShaderParameter& o) { name=o.name; int* p=&unk1C; const int* q=&o.unk1C; p[0]=q[0]; p[1]=q[1]; p[2]=q[2]; p[3]=q[3]; p[4]=q[4]; p[5]=q[5]; p[6]=q[6]; unk38=o.unk38; unk3C=o.unk3C; return *this; } }; }
// FUNCTION: 0x00459730 std::_Copy_backward_opt
template Renderer::ShaderParameter* std::_Copy_backward_opt(Renderer::ShaderParameter*, Renderer::ShaderParameter*, Renderer::ShaderParameter*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

