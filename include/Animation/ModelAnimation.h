#pragma once
// Drafted by tools/gen_headers.py for Animation::ModelAnimation: verify and
// fix; every line is from what matched files prove.
#include "Gff4/ListReader.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Resources.h"
#include "ECBase/ECString.h"
#include <vector>
#include <stddef.h>
class Elem;
class OutTrack;

namespace Animation
{
class ModelAnimationNode;

class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint
{
  public:
    void BindTracks(const std::vector<Elem> &bones,
                    OutTrack *outTracks);     // 0x008164C0
    int FindEventIndex(double t);             // 0x00815EE0
    void *MakeTrackRef(void *out, void *arg); // 0x00815800
    // VC8 passes a hidden most-derived argument for the virtual base.
    ModelAnimation(Resources *res1, Resources *res2);        // 0x00816770
    void Load();                                             // 0x00815FB0
    virtual ~ModelAnimation();                               // 0x00816870; slot 0, 0x00816960 (scalar deleting
                                                             // destructor)
    virtual void GetMemoryFootprint(int *bytes, int *other); // slot 1, 0x008158E0

    float clipLength;        // +0x8
    ECBase::ECString name;   // +0xC
    int unk28;               // +0x28
    unsigned char unk2C;     // +0x2C
    unsigned char unk2d;     // +0x2D
    unsigned char flag2e;    // +0x2E
    char pad_002F[0x1];      // +0x2F nothing proves a field here
    Resources r30;           // +0x30
    Resources r34;           // +0x34
    Gff4::ListReader list38; // +0x38
    struct TrackArray
    {
        ModelAnimationNode *data;
        unsigned count;
    } tracks; // +0x48
};
} // namespace Animation
typedef char Animation__ModelAnimation_size[sizeof(Animation::ModelAnimation) == 0x88 ? 1 : -1];
typedef char Animation__ModelAnimation_off_clipLength[offsetof(Animation::ModelAnimation, clipLength) == 0x8 ? 1 : -1];
typedef char Animation__ModelAnimation_off_name[offsetof(Animation::ModelAnimation, name) == 0xC ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk28[offsetof(Animation::ModelAnimation, unk28) == 0x28 ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk2C[offsetof(Animation::ModelAnimation, unk2C) == 0x2C ? 1 : -1];
typedef char Animation__ModelAnimation_off_unk2d[offsetof(Animation::ModelAnimation, unk2d) == 0x2D ? 1 : -1];
typedef char Animation__ModelAnimation_off_flag2e[offsetof(Animation::ModelAnimation, flag2e) == 0x2E ? 1 : -1];
typedef char Animation__ModelAnimation_off_r30[offsetof(Animation::ModelAnimation, r30) == 0x30 ? 1 : -1];
typedef char Animation__ModelAnimation_off_r34[offsetof(Animation::ModelAnimation, r34) == 0x34 ? 1 : -1];
typedef char Animation__ModelAnimation_off_list38[offsetof(Animation::ModelAnimation, list38) == 0x38 ? 1 : -1];
typedef char Animation__ModelAnimation_off_tracks[offsetof(Animation::ModelAnimation, tracks) == 0x48 ? 1 : -1];
