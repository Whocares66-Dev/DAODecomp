#include <string>
#include <algorithm>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace Renderer { struct ShaderParameter { std::wstring name; int unk1C,unk20,unk24,unk28,unk2C,unk30,unk34; unsigned char unk38; int unk3C; __forceinline ShaderParameter& operator=(const ShaderParameter& o) { name=o.name; int* p=&unk1C; p[0]=o.unk1C; p[1]=o.unk20; p[2]=o.unk24; p[3]=o.unk28; p[4]=o.unk2C; p[5]=o.unk30; p[6]=o.unk34; unk38=o.unk38; unk3C=o.unk3C; return *this; } }; }
// FUNCTION: 0x00459960 std::_Fill<Renderer::ShaderParameter *,Renderer::ShaderParameter>
template void std::_Fill(Renderer::ShaderParameter*, Renderer::ShaderParameter*, const Renderer::ShaderParameter&);
