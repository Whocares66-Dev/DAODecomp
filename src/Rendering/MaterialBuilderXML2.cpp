// The original translation unit of the object 0x0050B360..0x0050B8C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The material builder's source file (0x00508D50..0x0050D8F0):
// MaterialBuilderXML2 and its element builders (the Temp classes), in the exe's
// order. Their functions are interleaved in the exe, so they were one
// translation unit.
#include "Renderer/FrameBufferEffect.h"
#include "Graphics/TemplateShaderParamRef.h"
#include <wchar.h>
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/ExpatApi.h"
#include "Graphics/MaterialBuilderXML2.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialLogicTestTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialRequiredStreamTemp.h"
#include "Graphics/MaterialEffectStageTemp.h"
#include "Graphics/MaterialParamSetTemp.h"
#include "Graphics/MaterialParamSetRef.h"
#include "Graphics/MaterialUnknownTemp.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Graphics/MaterialArtEffectTexture.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialParamRef.h"
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/MaterialLogicBlock.h"

namespace Math
{
struct Matrix4x4f;

struct Vector4f;

struct Color4f;

} // namespace Math

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// the address library's String: the engine's text-to-number helpers, called on
// an ECString

// the exe calls these vector members out of line (one folded body each:
// 0x0049D170 for 4-byte elements, 0x0040AB40 for strings). The 4-byte one's
// body is visible here, as the original unit's <vector> gave it, but not
// inlined: StartElement's cleanup-state stores land as in the exe only when the
// optimizer sees what push_back touches (an address passed to a call whose body
// is hidden counts as escaped; docs/compiler_tips.md). Why the original did not
// inline these in-class STL members is open (dev/2026-11-24-open-shims.md).
template <> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template <> void std::vector<Graphics::MaterialParam *>::push_back(Graphics::MaterialParam *const &value);

template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &value);

template <> void std::vector<Graphics::MaterialSemanticTemp *>::push_back(Graphics::MaterialSemanticTemp *const &value);

template <> void std::vector<Graphics::MaterialPassTemp *>::push_back(Graphics::MaterialPassTemp *const &value);

template <> void std::vector<Graphics::MaterialBuilderTemp *>::push_back(Graphics::MaterialBuilderTemp *const &value);

namespace ECBase
{
// 0x0050BA70 (one folded body for 4-byte elements): the last element moves into
// the removed one's place
template <> void ECDynArray<void *>::RemoveAt(unsigned int index);

} // namespace ECBase

// <windows.h> (through MaterialTechnique.h) maps FindResource to
// FindResourceW/A; the engine member is FindResource
#undef FindResource

namespace Renderer
{
void *__cdecl FindFrameBufferEffect(void *name);

void __cdecl ProcessFBEffectRequests();

void __cdecl QueueFBEffectRequest(void *owner, void *file, void *effect);

} // namespace Renderer

namespace Graphics
{
class ShaderParamValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(void *v);
};

} // namespace Graphics

// FUNCTION: 0x0050B360
Graphics::MaterialParam *Graphics::MaterialInternalParamTemp::CreateParam()
{
    MaterialParam *r;
    if (type.EqualsNoCase(L"Texture"))
    {
        r = Graphics::MaterialTextureParam::Create(&name, &samplerName.ToNarrow(), stage);
    }
    else if (type.EqualsNoCase(L"Matrix4x4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"InternalDataReference"))
    {
        r = (MaterialParam *)Graphics::MaterialParamRef::Create(&name);
    }
    else if (type.EqualsNoCase(L"Float"))
    {
        r = Graphics::TemplateShaderParam<float>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Color4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Color4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Vector4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Vector4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Vector4fArray"))
    {
        r = (MaterialParam *)Graphics::MaterialParamVector4Array::Create(&name);
    }
    else
    {
        r = 0;
    }
    if (r != 0)
    {
        r->usage = usage;
    }
    return r;
}

// FUNCTION: 0x0050B4C0
void Graphics::MaterialInternalParamTemp::Build()
{
    param = CreateParam();
}

// The map's value at a found iterator, or its default: emitted in this file for
// Map<unsigned int, void*> (its body is visible to MaterialPassTemp's AddParam
// and AddInternalParam below, as the exe's register use there shows).
// FUNCTION: 0x0050B4D0
template <> void *&Map<unsigned int, void *>::ValueOrDefault(const Iterator &i)
{
    if (i.valid)
        return const_cast<void *&>(i.it->second);
    return defaultValue;
}

// FUNCTION: 0x0050B510
void *Graphics::MaterialBuilderXML2::FindParamSet(const wchar_t *name)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp *>::iterator it = paramSets.begin(); it != paramSets.end(); ++it)
    {
        if (_wcsicmp(static_cast<MaterialParamSetTemp *>(*it)->name.c_str(), name) == 0)
            return *it;
    }
    return 0;
}

// IndexOf's body is visible here (one out-of-line COMDAT, 0x0063C4B0 for
// <unsigned int>): AddParam keeps the found parameter in a register across the
// call and passes a copy by address.

namespace ECBase
{
template <class T> __declspec(noinline) int ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}

} // namespace ECBase

// The pass looks its parameters up by name id through a by-value helper: the id
// is stored in an argument slot and its address passed to TryFind in both
// branches.
static __forceinline Map<unsigned int, void *>::Iterator FindById(Map<unsigned int, void *> &map, unsigned int id)
{
    return map.TryFind(id);
}
