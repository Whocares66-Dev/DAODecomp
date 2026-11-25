#include "Graphics/MaterialObjectInstance.h"

// 0x007F93A0, out of line in the exe (one COMDAT for the provider maps)
template<> void Map<unsigned int, void*>::Tree::_Mybase::clear();

// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    textureParameters.clear();
    vector4Providers.entries.clear();
    vector4ArrayProviders.entries.clear();
    floatProviders.entries.clear();
    matrixProviders.entries.clear();
}
