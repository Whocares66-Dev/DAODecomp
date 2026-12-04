// The original translation unit of the object 0x0050B8C0..0x0050BD10 (tools/tu_map.py), functions in exe order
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
#include "ECBase/ECDynArrayOps.h"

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
// is hidden counts as escaped; dev/compiler_tips.md). Why the original did not
// inline these in-class STL members is open (dev/2026-11-24-open-shims.md).
template <> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

// <windows.h> (through MaterialTechnique.h) maps FindResource to
// FindResourceW/A; the engine member is FindResource
#undef FindResource

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

void __cdecl ProcessFBEffectRequests();

void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);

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

// FUNCTION: 0x0050B8C0
Graphics::MaterialTechniqueTemp::~MaterialTechniqueTemp()
{
    unsigned int n = passes.size();
    for (unsigned int i = 0; i < n; ++i)
    {
        delete passes[i];
    }
}

// FUNCTION: 0x0050BB20
Graphics::MaterialLogicTemp::~MaterialLogicTemp()
{
    unsigned int i = data.size();
    while (i != 0)
    {
        --i;
        delete data[i];
        data[i] = 0;
    }
    data.Clear(false);
    if (technique != 0)
    {
        delete technique;
    }
}

// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    technique = new MaterialTechnique();
    // the technique's name setter is folded with
    // MaterialPass::SetVertexShaderName (0x00503980); MaterialTechnique.h still
    // declares the strings as std::wstring (the exe's are ECStrings, same layout)
    reinterpret_cast<MaterialPass *>(technique)->SetVertexShaderName(reinterpret_cast<const std::wstring &>(name));
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialPassTemp *e = passes[i];
        technique->AddPass(e->GetPass());
        delete e;
    }
    passes.Clear(false);
    technique->Validate();
}
