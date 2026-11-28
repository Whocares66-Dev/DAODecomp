#pragma once
// Animation::BlendNode, 0x30 bytes (DAOAddressLibrary structs.csv:
// Object::BuildClipLists 0x0054D4B0, the array constructor 0x0054C9E0 push
// 0x30). Element type INFERRED (dev/ANIMATION.md); Object::blendNodes (+0x208)
// holds them.
namespace Animation
{
struct BlendNode
{
    float value; // +0x00 (Animation::BlendTreeFloat 0x0054441A)
    char pad04[0x1C - 0x04];
    int firstChild;       // +0x1C (BuildClipLists 0x0054D5FF)
    int childCount;       // +0x20 (0x0054D602)
    float weight;         // +0x24 (0x0054D5FC)
    unsigned short track; // +0x28 (INFERRED)
    unsigned short time;  // +0x2A (INFERRED)
    char pad2C[0x30 - 0x2C];
};
} // namespace Animation
