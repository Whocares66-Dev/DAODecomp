// The original translation unit of the object 0x0050FF90..0x00510090 (tools/tu_map.py), functions in exe order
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

#include "Graphics/MaterialParamVector4Array.h"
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

namespace Graphics
{
// From src/Rendering/0x00510020_Graphics_TemplateShaderParam_Apply.cpp
// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply
template bool Graphics::TemplateShaderParam<float>::Apply(void *vs, void *ps, void *unknown, void *driver);

} // namespace Graphics
