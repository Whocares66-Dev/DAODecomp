#include "Graphics/MaterialParameterBlock.h"

// FUNCTION: 0x00898550
void Graphics::MaterialParameterBlock::WriteFloatParameter(void *param,
                                                           void *src) {
  WriteParameter(param, src, 0);
}
