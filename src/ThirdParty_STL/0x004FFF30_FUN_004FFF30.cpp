// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004FF6C0 std::uninitialized_fill_n<Graphics::MaterialTextureDeclaration*,unsigned int,Graphics::MaterialTextureDeclaration> cannot be right because the VC8 vector::_Insert_n calls vector::_Ufill, and the existing matched source 0x004FF6C0_std_uninitialized_fill_n.cpp instantiates vector::_Ufill. Zero bytes differ; only this reference name fails. Specialized std::wstring destructor declaration restored the exception state and exact bytes.
// Keep the STL alias separate from the ABI string declaration in the verified header.
#define wstring _LibraryWstring
#pragma strict_gs_check(on)
#include <memory>
#include <stdexcept>
#include <string>
#undef wstring
#include "Graphics/MaterialTextureDeclaration.h"
namespace std {
inline void assignMaterialTexture(Graphics::MaterialTextureDeclaration& target, const Graphics::MaterialTextureDeclaration& source) {
    typedef basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > String;
    target.parameterNameId = source.parameterNameId;
    *reinterpret_cast<String*>(&target.prefix) = *reinterpret_cast<const String*>(&source.prefix);
    *reinterpret_cast<String*>(&target.suffix) = *reinterpret_cast<const String*>(&source.suffix);
    target.defaultNameId = source.defaultNameId;
}
template<> inline void _Fill(Graphics::MaterialTextureDeclaration* first, Graphics::MaterialTextureDeclaration* last, const Graphics::MaterialTextureDeclaration& value) {
    for (; first != last; ++first) assignMaterialTexture(*first, value);
}
}
#include <vector>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
inline wstring::~wstring() { reinterpret_cast<basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >*>(this)->~basic_string(); }
}
template<> std::vector<Graphics::MaterialTextureDeclaration>::vector(size_type);
template<> void std::vector<Graphics::MaterialTextureDeclaration>::resize(size_type);
// FUNCTION: 0x004FFF30 std::vector<Graphics::MaterialTextureDeclaration>::_Insert_n
template class std::vector<Graphics::MaterialTextureDeclaration>;
