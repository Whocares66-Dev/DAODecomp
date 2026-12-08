#pragma once
// Animation::ClipContribution, 0x14 bytes (structs.csv: the constructor
// 0x0054CAB0 zeroes five dwords). Element type INFERRED (dev/ANIMATION.md);
// Object::overrideClips (+0x218) and additiveClips (+0x228) hold them.
namespace Animation
{
struct ClipContribution
{
    float scale[3];       // +0x00 (CollectActiveClips 0x00814B62)
    float weight;         // +0x0C (CollectActiveClips 0x00814B06)
    unsigned short track; // +0x10 (CollectActiveClips 0x00814B5A)
    unsigned short time;  // +0x12 (CollectActiveClips 0x00814B52)
};
} // namespace Animation
typedef char Animation__ClipContribution_size[sizeof(Animation::ClipContribution) == 0x14 ? 1 : -1];
