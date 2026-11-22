#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class TemplateShaderParam {
public:
    virtual ~TemplateShaderParam();
};
}

// FUNCTION: 0x0050FBB0
Graphics::TemplateShaderParam::~TemplateShaderParam()
{
    ((Graphics::IMemoryFootprint*)this)->Graphics::IMemoryFootprint::~IMemoryFootprint();
}
