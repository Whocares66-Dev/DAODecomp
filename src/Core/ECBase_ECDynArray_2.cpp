#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "Animation/ModelAnimation.h"
#include <vector>
#include <string>
#include <string.h>

namespace std
{
template <> basic_string<wchar_t>::~basic_string();
}

// The array is Graphics::MaterialObject::declaredTextures (+0x10C; ClearParameters 0x00501A50, Load 0x00502CD0),
// an ECDynArray<Graphics::MaterialTextureDeclaration>. With that class (its destructor out of line) VC8 calls
// vector::_Tidy out of line instead of inlining it as the exe does, so this copy of its layout stays until the
// difference is found.
namespace Online
{
class WStringPair
{
  public:
    WStringPair();

    int unk0[2];
    std::wstring unk8;
    std::wstring unk24;
};
} // namespace Online

// From src/Core/0x00500C20_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00500C20
template <> void ECBase::ECDynArray<Online::WStringPair>::Clear(bool release)
{
    if (release)
    {
        erase(begin(), end());
        std::vector<Online::WStringPair>().swap(*this);
    }
    else
    {
        if (!empty())
            resize(0);
    }
}

// From src/Core/0x005404E0_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x005404E0
void GraphicsStructures::ObjectNodeEmitter::RemoveAt(unsigned int index,
                                                     GraphicsStructures::Array<GraphicsStructures::Splat> *array)
{
    // 0x50: a splat's size (Splat has no definition yet)
    unsigned int n = array->size - 1;
    if (index != n)
    {
        memmove(&(*array)[index], &(*array)[index + 1], (array->size - index) * 0x50 - 0x50);
    }
    array->SetSize(n);
}

// From src/Core/0x0054C810_ECBase_ECDynArray_ECDynArray.cpp
// GraphicsStructures::Object's clip key cursors (+0x18C; Object::Object 0x0054F990)
// FUNCTION: 0x0054C810 ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray
template ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray(unsigned int count);

// From src/Core/0x0054CB50_ECBase_ECDynArray_Clear.cpp
// GraphicsStructures::ObjectNodeEmitter::shapes (+0x4C4; Object::UnbindEmittersFromPhysics 0x0054E0C0)
// FUNCTION: 0x0054CB50 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear(bool release);
