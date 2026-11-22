#include <algorithm>
#include "Graphics/MaterialTextureDeclaration.h"

// The opaque string header does not declare the game's external assignment.
// Describe its thiscall entry point without changing the verified layout.
class StringAssignmentABI {
public:
    std::wstring& FUN_004c2ab0(const std::wstring& other);
};

// FUNCTION: 0x004FEB10 std::_Fill<Graphics::MaterialTextureDeclaration *,Graphics::MaterialTextureDeclaration>
template<> void std::_Fill<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration>(
    Graphics::MaterialTextureDeclaration* first, Graphics::MaterialTextureDeclaration* last,
    const Graphics::MaterialTextureDeclaration& value)
{
    for (; first != last; ++first) {
        first->parameterNameId = value.parameterNameId;
        reinterpret_cast<StringAssignmentABI*>(&first->prefix)->FUN_004c2ab0(value.prefix);
        reinterpret_cast<StringAssignmentABI*>(&first->suffix)->FUN_004c2ab0(value.suffix);
        first->defaultNameId = value.defaultNameId;
    }
}