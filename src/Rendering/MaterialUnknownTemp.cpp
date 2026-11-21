#include "../../include/Graphics/MaterialUnknownTemp.h"

__declspec(noinline) Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind) { this->kind = kind; }

// FUNCTION: 0x0050AC70
Graphics::MaterialUnknownTemp::MaterialUnknownTemp() : MaterialBuilderTemp(0x100)
{
}
