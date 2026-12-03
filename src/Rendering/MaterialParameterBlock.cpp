// The original translation unit of the object 0x0050F910..0x0050FF90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialParamRef.h"

namespace Graphics
{
class MaterialDriver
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
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C(void *vs, int slot, const void *data, unsigned size);
    virtual void vf140(unsigned short slot, const void *data, unsigned count);
    virtual void vf144();
    virtual void vf148(unsigned short slot, const void *data, unsigned count);
};

} // namespace Graphics

#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialTextureParam.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/TemplateShaderParamRef.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
template <class T> unsigned int TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template <class T> bool TemplateShaderParam<T>::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    return true;
}

} // namespace Graphics

#include "Graphics/MaterialPass.h"
#include "Graphics/GraphicsDriver.h"
#include <string.h>

namespace
{
__forceinline void CopyRange(const Graphics::MaterialParameterBlock *block, const unsigned short &offset,
                             const unsigned short &count, const void *data, unsigned int bytes)
{
    memcpy(reinterpret_cast<void *>((offset << 4) + block->parameterOffset +
                                    reinterpret_cast<unsigned int>(Graphics::MaterialPass::s_parameterPoolBlock)),
           data, bytes < static_cast<unsigned int>(count << 4) ? bytes : static_cast<unsigned int>(count << 4));
}

} // namespace

#include <string>
#include <vector>

namespace std
{
template __declspec(noinline) basic_string<wchar_t>::basic_string();

template <> basic_string<wchar_t>::~basic_string();

} // namespace std

#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"

template <>
__declspec(noinline) void std::vector<Graphics::MaterialPass *>::push_back(Graphics::MaterialPass *const &value)
{
    if (_Mylast != _Myend)
        *_Mylast++ = value;
    else
        _Insert_n(end(), 1, value);
}

#include "Graphics/MaterialLogicBlock.h"
#include "Stub.h"

extern int g_graphicsDetailLevel;

extern "C" void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>

namespace
{
typedef Graphics::MaterialLogicBlock StdLayoutClass0;

typedef char StdOffset0_children[offsetof(StdLayoutClass0, children) == 0x4 ? 1 : -1];

typedef char StdOffset0_technique14[offsetof(StdLayoutClass0, technique14) == 0x14 ? 1 : -1];

typedef char StdOffset0_flag18[offsetof(StdLayoutClass0, flag18) == 0x18 ? 1 : -1];

typedef char StdOffset0_unk1C[offsetof(StdLayoutClass0, unk1C) == 0x1C ? 1 : -1];

} // namespace

namespace Graphics
{

}

namespace Graphics
{

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x0050FA80
template <> TemplateShaderParam<float>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x0050FBB0
template <> TemplateShaderParam<float>::~TemplateShaderParam()
{
}

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x0050FBE0
template <>
TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

} // namespace Graphics

namespace Graphics
{
// From src/Rendering/0x0050FCA0_Graphics_TemplateShaderParam_GetValueSize.cpp
// FUNCTION: 0x0050FCA0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize
template unsigned int Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize();

// FUNCTION: 0x0050FCB0
template <> void TemplateShaderParam<Math::Matrix4x4f>::SetValue(const void *data, unsigned int, void *block)
{
    MaterialParameterBlock *parameters = static_cast<MaterialParameterBlock *>(block);
    if (flag1C != 0)
    {
        Math::Matrix4x4f transposed;
        const_cast<Math::Matrix4x4f *>(static_cast<const Math::Matrix4x4f *>(data))->Transpose(&transposed);
        parameters->WriteParameter(this, &transposed, sizeof(transposed));
        return;
    }
    parameters->WriteParameter(this, const_cast<void *>(data), sizeof(Math::Matrix4x4f));
}

// FUNCTION: 0x0050FD00
template <> TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FD10
template <>
TemplateShaderParam<Math::Vector4f>::TemplateShaderParam(const void *name, int usage)
    : MaterialParam(usage), value(0.0f, 0.0f, 0.0f, 1.0f)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// FUNCTION: 0x0050FDD0
template <> TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FDE0
template <> TemplateShaderParam<Math::Color4f>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// FUNCTION: 0x0050FEA0
template <> TemplateShaderParam<Math::Color4f>::~TemplateShaderParam()
{
}

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x0050FF50
template <> void TemplateShaderParam<float>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteFloatParameter(this, const_cast<void *>(data));
}

// FUNCTION: 0x0050FF70
template <> void TemplateShaderParam<Math::Vector4f>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteVector4Parameter(this, data);
}

// folded in the exe with Graphics::TemplateShaderParam<Math::Vector4f>::SetValue (0x0050FF70)
template <> void TemplateShaderParam<Math::Color4f>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteVector4Parameter(this, data);
}

// folded in the exe with Stub::ReturnTwo (0x004CCAE0)
template <> int TemplateShaderParam<Math::Vector4f>::GetType()
{
    return 2;
}

// folded in the exe with Stub::ReturnFour (0x00A11120)
template <> int TemplateShaderParam<Math::Color4f>::GetType()
{
    return 4;
}

// folded in the exe with Stub::ReturnFive (0x0046E640)
template <> int TemplateShaderParam<Math::Matrix4x4f>::GetType()
{
    return 5;
}

// folded in the exe with 0x00A11390
template <> void *TemplateShaderParam<float>::GetValueAddress()
{
    return &value;
}

// folded in the exe with 0x00A11390
template <> void *TemplateShaderParam<Math::Color4f>::GetValueAddress()
{
    return &value;
}
} // namespace Graphics
