#include "../../include/D3DDriver/ScratchTextureKey.h"

using namespace D3DDriver;

// From src/Rendering/0x00875300_D3DDriver_ScratchTextureKey_operator.cpp
// FUNCTION: 0x00875300
int ScratchTextureKey::operator<(const ScratchTextureKey& o) const
{
	return width < o.width
		|| (width == o.width && height < o.height)
		|| (width == o.width && height == o.height && format < o.format);
}
