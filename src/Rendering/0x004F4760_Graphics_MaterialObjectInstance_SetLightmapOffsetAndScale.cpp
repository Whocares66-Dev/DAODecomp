#include "Graphics/MaterialObjectInstance.h"

// 0x00C303A4: the parameter name, a std::wstring built at startup; the address library names it as a local static of
// this function (SetLightmapOffsetAndScale::s_lightmapOffsetAndScaleParamName), which C++ cannot declare from here
extern int DAT_00c303a4;

// FUNCTION: 0x004F4760
void Graphics::MaterialObjectInstance::SetLightmapOffsetAndScale(void* value)
{
    SetParameter((void*)&DAT_00c303a4, value, 0);
}
