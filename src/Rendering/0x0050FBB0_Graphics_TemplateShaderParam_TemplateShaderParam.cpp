#include "Graphics/TemplateShaderParam.h"

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).
// FUNCTION: 0x0050FBB0
template<> Graphics::TemplateShaderParam<float>::~TemplateShaderParam() {}
