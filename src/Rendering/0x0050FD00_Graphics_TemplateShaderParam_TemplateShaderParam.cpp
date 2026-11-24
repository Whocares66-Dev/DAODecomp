#include "Graphics/TemplateShaderParam.h"
namespace Math { struct Matrix4x4f; }

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).
// FUNCTION: 0x0050FD00
template<> Graphics::TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam() {}
