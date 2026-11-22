#include <algorithm>
#include "Graphics/MaterialTextureDeclaration.h"  // verified class header (tools/adopt.py)

namespace std {
template<>
Graphics::MaterialTextureDeclaration* _Copy_backward_opt<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, forward_iterator_tag>(
    Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x004FEE70 std::copy_backward<Graphics::MaterialTextureDeclaration*>
void* g_0_0 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&std::copy_backward<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;
void* g_0_1 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&stdext::unchecked_copy_backward<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;

