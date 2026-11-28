#pragma once
// Animation::ClipContribution, 0x14 bytes (structs.csv: the constructor
// 0x0054CAB0 zeroes five dwords). Element type INFERRED (dev/ANIMATION.md);
// Object::overrideClips (+0x218) and additiveClips (+0x228) hold them.
namespace Animation
{
struct ClipContribution
{
    char pad00[0x0C];
    float weight; // +0x0C (CollectActiveClips 0x00814B06)
    char pad10[0x14 - 0x10];
};
} // namespace Animation
