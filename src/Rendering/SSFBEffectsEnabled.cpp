// The original translation unit of the object 0x0046F670..0x0046F760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define protected public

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

extern Eclipse::IGraphicsInternal *g_graphics;

#include "Renderer/ISubmissionSwitch.h"
#include "Renderer/SSShadowsEnabled.h"
#include "Renderer/SubmissionClass.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IRenderableNode.h"
#include "SmartData/Attribute.h"
#undef protected

namespace std
{
template __declspec(noinline) bool vector<void *>::empty() const;

}

void _invalid_parameter_noinfo();

// From src/Rendering/0x0046F670_Renderer_SSFBEffectsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F670
bool Renderer::SSFBEffectsEnabled::IsEnabled()
{
    return g_frameEffectsEnabled;
}

// From src/Rendering/0x0046F680_Renderer_ISubmissionSwitch_Create.cpp
// FUNCTION: 0x0046F680
void *Renderer::ISubmissionSwitch::Create(int type)
{
    ISubmissionSwitch *result = 0;
    switch (type)
    {
    case 0:
        result = new SSShadowsEnabled();
        break;
    case 1:
        result = new SSFBEffectsEnabled();
        break;
    }
    return result;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool Renderer::ISubmissionSwitch::IsEnabled()
{
    return true;
}

Renderer::SSFBEffectsEnabled *CreateSSFBEffectsEnabledForVtable()
{
    return new Renderer::SSFBEffectsEnabled;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::SSFBEffectsEnabled::vf08()
{
    return 1;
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
#pragma inline_depth()

// From
// src/Rendering/0x0046F700_Renderer_SubmissionClass_GetFirstObjectMaterial.cpp
// FUNCTION: 0x0046F700
inline __declspec(noinline) bool Renderer::SubmissionClass::GetFirstObjectMaterial(void **out)
{
    std::vector<void *> *v = &objects;
    if (!v->empty())
    {
        void **p;
        int n = 0;
        if (v->_Myfirst == 0 || (n = ((int)v->_Mylast - (int)v->_Myfirst) >> 2) == 0)
        {
            p = (void **)&ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
        }
        else
        {
            if (!((unsigned int)n > 0u))
            {
                _invalid_parameter_noinfo();
            }
            p = v->_Myfirst;
        }
        Graphics::IRenderableNode *o = (Graphics::IRenderableNode *)*p;
        void *m = o->GetMaterialInstance();
        if (m != 0)
        {
            void *r = ((SmartData::Attribute<void *> *)m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}

extern __declspec(selectany) bool (Renderer::SubmissionClass::*const g_emit_SubmissionClass_GetFirstObjectMaterial)(
    void **) = &Renderer::SubmissionClass::GetFirstObjectMaterial;
