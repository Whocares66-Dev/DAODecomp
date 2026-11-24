#include "Graphics/TemplateShaderParam.h"
namespace Math { struct Color4f; }

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).
// FUNCTION: 0x0050FEA0
template<> Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam() {}
