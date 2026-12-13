#pragma once
#include "Multithreading/SynchSafePointer.h"

namespace ECBase
{
class ECString;
}
namespace Graphics
{
class GraphicsDriver;
}
namespace GraphicsStructures
{
class Morph;
Multithreading::SynchSafePointer<Morph> LoadMorph(const ECBase::ECString *name,
                                                  Graphics::GraphicsDriver *device); // 0x0057A260
} // namespace GraphicsStructures
