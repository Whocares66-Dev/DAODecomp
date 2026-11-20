#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Graphics {
class MaterialTextureDeclaration {
public:
    unsigned int parameterNameId;
    std::wstring prefix;
    std::wstring suffix;
    unsigned int defaultNameId;
    MaterialTextureDeclaration(const MaterialTextureDeclaration& source);
    ~MaterialTextureDeclaration();
};
}
// FUNCTION: 0x004FECA0 std::_Uninit_copy<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*>
void* g_0_0 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*>;
void* g_0_1 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, std::allocator<Graphics::MaterialTextureDeclaration>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, std::allocator<Graphics::MaterialTextureDeclaration>>;

