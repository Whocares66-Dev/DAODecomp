#pragma once
namespace GraphicsStructures
{
// Each emitter and particle type keeps its own random stream.
static inline unsigned NextParticleSeed(unsigned seed)
{
    return seed * 0x343fd + 0x269ec3;
}
} // namespace GraphicsStructures
