#pragma once
// Graphics::MemoryFootprintTally: what CollectResourceFootprint adds a resource
// to (MemoryFootprintTally::Add 0x008707A0). Only the flags word is known:
// +0x24, read by Add at 0x008707A4 (structs.csv); ObjectNodeMesh 0x0055A900
// sets bit 0 of it around the node's own resource visit.
namespace Graphics
{
class MemoryFootprintTally
{
  public:
    char unk00[0x24];   // +0x00
    unsigned int flags; // +0x24
};
} // namespace Graphics
