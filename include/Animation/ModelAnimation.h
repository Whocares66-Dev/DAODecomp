#pragma once
// Drafted by tools/gen_headers.py for Animation::ModelAnimation: verify and fix; every line is from what matched files prove.
#include "Gff4/ListReader.h"
#include "Graphics/IMemoryFootprint.h"
#include "Resources.h"
#include <string>
#include <vector>
#include <stddef.h>
class Elem; class OutTrack;

namespace Animation {
class ModelAnimation : public Graphics::IMemoryFootprint {
public:
    void BindTracks(const std::vector<Elem>& bones, OutTrack* outTracks);  // 0x008164C0
    int FindEventIndex(double t);  // 0x00815EE0
    void* MakeTrackRef(void* out, void* arg);  // 0x00815800
    ModelAnimation(Resources* res1, Resources* res2);  // 0x00816770
    virtual ~ModelAnimation();  // slot 0, 0x00816960 (scalar deleting destructor)
    virtual void GetMemoryFootprint(int* bytes, int* other);  // slot 1, 0x008158E0

    int* unk4;  // +0x4
    float clipLength;  // +0x8
    std::wstring name;  // +0xC
    int unk28;  // +0x28
    unsigned char unk2C;  // +0x2C
    unsigned char unk2d;  // +0x2D
    unsigned char flag2e;  // +0x2E
    char pad_002F[0x1];  // +0x2F nothing proves a field here
    Resources r30;  // +0x30
    Resources r34;  // +0x34
    Gff4::ListReader list38;  // +0x38
    char unk48[8];  // +0x48 (a ModelAnimationArray: no header yet)
    char pad_0050[0x38];  // +0x50 to the end, nothing proves a field
};
}
typedef char Animation__ModelAnimation_size[sizeof(Animation::ModelAnimation) == 0x88 ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk4[offsetof(Animation::ModelAnimation, unk4) == 0x4 ? 1 : -1];
typedef char Animation__ModelAnimation_off_clipLength[offsetof(Animation::ModelAnimation, clipLength) == 0x8 ? 1 : -1];
typedef char Animation__ModelAnimation_off_name[offsetof(Animation::ModelAnimation, name) == 0xC ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk28[offsetof(Animation::ModelAnimation, unk28) == 0x28 ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk2C[offsetof(Animation::ModelAnimation, unk2C) == 0x2C ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk2d[offsetof(Animation::ModelAnimation, unk2d) == 0x2D ? 1 : -1];
typedef char Animation__ModelAnimation_off_flag2e[offsetof(Animation::ModelAnimation, flag2e) == 0x2E ? 1 : -1];
typedef char Animation__ModelAnimation_off_r30[offsetof(Animation::ModelAnimation, r30) == 0x30 ? 1 : -1];
typedef char Animation__ModelAnimation_off_r34[offsetof(Animation::ModelAnimation, r34) == 0x34 ? 1 : -1];
typedef char Animation__ModelAnimation_off_list38[offsetof(Animation::ModelAnimation, list38) == 0x38 ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk48[offsetof(Animation::ModelAnimation, unk48) == 0x48 ? 1 : -1];
