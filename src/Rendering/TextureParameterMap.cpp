#include "../../include/Graphics/TextureParameterMap.h"

// FUNCTION: 0x004F4D90
Graphics::TextureParameterMap::TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object)
{
    defaultValue.operator=((ResourceHandle*)&handle_object);
}

// FUNCTION: 0x004F4E30
Graphics::TextureParameterMap::~TextureParameterMap()
{
}
