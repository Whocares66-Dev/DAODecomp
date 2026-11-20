#include <string>
#include <memory>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}
namespace Graphics {
struct MaterialTextureDeclaration {
    unsigned int parameterNameId;
    std::wstring prefix;
    std::wstring suffix;
    unsigned int defaultNameId;
};
}
// FUNCTION: 0x004FEEC0 std::_Destroy_range<Graphics::MaterialTextureDeclaration*>
template void std::_Destroy_range(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, std::allocator<Graphics::MaterialTextureDeclaration>&, std::_Nonscalar_ptr_iterator_tag);
