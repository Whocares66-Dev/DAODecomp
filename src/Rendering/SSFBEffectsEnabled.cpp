// The original translation unit of the object 0x0046F670..0x0046F760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/SSFBEffectsEnabled.h"

bool g_frameEffectsEnabled;

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Texture.h"
#include <intrin.h>
#include "Graphics/TextureParameterMap.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialParameterNames.h"
#include <string.h>
#include "dao_vc8_intrin.h"
#include "Stub.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"
#include "TexManager/TextureManager.h"
#include <wchar.h>
#include "MaterialObjectRef.h"

namespace
{
typedef Graphics::MaterialObjectInstance MaterialInstance;

typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;

} // namespace

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Math::VectorUA4f>::ParameterAccessByValue(const void *src)
    : value(src)
{
}

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Vector4Array>::ParameterAccessByValue(const void *src)
    : value(*static_cast<const Vector4Array *>(src))
{
}

#pragma intrinsic(_ReadWriteBarrier)

namespace Graphics
{
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance *&p)
{
    MaterialObjectInstance *n = p->inst44;
    if (!n)
        return false;
    p = n;
    return true;
}

} // namespace Graphics

template __declspec(noinline) bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;

// The declarations' out-of-range element (destroyed by 0x00491460, the folded ~MaterialTextureDeclaration, which no
// unit defines under its name): instantiated where that destructor is defined.
extern template Graphics::MaterialTextureDeclaration
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default;

extern ECBase::ECString DAT_00c303a4;

template __declspec(noinline) void Map<unsigned int, void *>::Tree::_Mybase::clear();

template __declspec(noinline) __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock *>::_Tidy();

template <> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock *>::~ECDynArray()
{
}

extern Eclipse::IGraphicsInternal *g_graphics;

// From src/Rendering/0x0046F670_Renderer_SSFBEffectsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F670
bool Renderer::SSFBEffectsEnabled::IsEnabled()
{
    return g_frameEffectsEnabled;
}

Renderer::SSFBEffectsEnabled *CreateSSFBEffectsEnabledForVtable()
{
    return new Renderer::SSFBEffectsEnabled;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void Renderer::SSFBEffectsEnabled::vf08()
{
}

// FUNCTION: 0x0046F6D0
void *Graphics::MaterialObjectInstance::ResolveShader()
{
    MaterialObjectInstance *p = this;
    while (AdvanceShaderInstance(p))
    {
    }
    if (p->semanticOverride.first)
        return (void *)p->semanticOverride.first->GetTechnique();
    return (void *)p->semantic->GetTechnique();
}

// The memory scan calls the checked iterator increment out of line.
#pragma inline_depth(2)

template <class Tree> static __forceinline void CountProviderMemory(const Tree &tree, int *bytes, int entrySize)
{
    struct
    {
        typename Tree::const_iterator it;
        bool valid;
    } scan;
    if (tree.size() != 0)
    {
        scan.it = tree.begin();
        scan.valid = true;
        do
        {
            *bytes += entrySize;
            if (!scan.valid)
                break;
            ++scan.it;
        } while (scan.it != tree.end() && scan.valid);
    }
}

#pragma inline_depth()
