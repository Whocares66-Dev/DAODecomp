#pragma once
// Animation::BlendNode, 0x30 bytes (DAOAddressLibrary structs.csv:
// Object::BuildClipLists 0x0054D4B0, the array constructor 0x0054C9E0 push
// 0x30). Element type INFERRED (dev/ANIMATION.md); Object::blendNodes (+0x208)
// holds them.
namespace Animation
{
struct BlendNode
{
    // A 4-vector copied as four dwords (Animation::BlendTreeVector4 0x00544AB0).
    struct Vector4
    {
        float x, y, z, w;
    };
    union {
        float value;       // +0x00 (Animation::BlendTreeFloat 0x0054441A)
        float rotation[4]; // +0x00 (Animation::BlendTreeRotation 0x00544700)
        Vector4 vector4;   // +0x00 (Animation::BlendTreeVector4 0x00544AB0)
    };
    float sample[3];      // +0x10 (passed to the track sampler)
    int firstChild;       // +0x1C (BuildClipLists 0x0054D5FF)
    int childCount;       // +0x20 (0x0054D602)
    float weight;         // +0x24 (0x0054D5FC)
    unsigned short track; // +0x28 (INFERRED)
    unsigned short time;  // +0x2A (INFERRED)
    int unk2C;            // +0x2C
};
} // namespace Animation
typedef char Animation__BlendNode_size[sizeof(Animation::BlendNode) == 0x30 ? 1 : -1];
