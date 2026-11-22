#include <algorithm>
#include "Graphics/MaterialTextureDeclaration.h"  // verified class header (tools/adopt.py)

// Keep the forward-iterator copy as a separate call, as in the original binary.
namespace std {
template<>
__declspec(noinline) Graphics::MaterialTextureDeclaration* _Copy_opt<
    Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*,
    forward_iterator_tag>(Graphics::MaterialTextureDeclaration* first,
    Graphics::MaterialTextureDeclaration* last, Graphics::MaterialTextureDeclaration* dest,
    forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}
}
// FUNCTION: 0x004FEC50 std::copy<Graphics::MaterialTextureDeclaration*>
void* g_0_0 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&std::copy<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;
void* g_0_1 = (void*)(Graphics::MaterialTextureDeclaration*(*)(Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration*))&stdext::unchecked_copy<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration* >;
