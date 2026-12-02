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
namespace ECBase
{
template <class T> class ECDynArray;
}
namespace GraphicsStructures
{
class ExportValue;
}

namespace Animation
{
class ModelAnimationNode;

// One row BindTracks fills per export value (8-byte stride; GraphicsStructures::Object
// keeps the rows in clipKeyCursors): the matching node's key data, or 0, and its key cursor.
struct TrackCursor
{
    // only the key pointer: the array's count constructor 0x0054C810 and resize
    // 0x0054C880 pass a default row whose second word is left unset
    TrackCursor() : keys(0)
    {
    }
    void *keys;
    unsigned short key;
};

class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint
{
  public:
    void BindTracks(const ECBase::ECDynArray<GraphicsStructures::ExportValue> &exportValues,
                    TrackCursor *cursors); // 0x008164C0
    int SweepEvents(unsigned int owner, const wchar_t *name, double dt, double from, double to, float notifyTime,
                    int startIndex, bool looping, bool emit); // 0x00815990
    int FindEventIndex(double t);                             // 0x00815EE0
    void *MakeTrackRef(void *out, void *arg);                 // 0x00815800
    // VC8 passes a hidden most-derived argument for the virtual base.
    ModelAnimation(Resources *res1, Resources *res2);        // 0x00816770
    void Load();                                             // 0x00815FB0
    virtual ~ModelAnimation();                               // 0x00816870; slot 0, 0x00816960 (scalar deleting
                                                             // destructor)
    virtual void GetMemoryFootprint(int *bytes, int *other); // slot 1, 0x008158E0

    float clipLength;            // +0x8
    ECBase::ECString name;       // +0xC
    int unk28;                   // +0x28
    unsigned char isOverride;    // +0x2C
    unsigned char isAdditive;    // +0x2D
    unsigned char isLoaded;      // +0x2E
    unsigned char unitScale;     // +0x2F (CollectActiveClips 0x00814AC6: 1 = unit scale)
    Resources animationResource; // +0x30
    Resources eventResource;     // +0x34
    Gff4::ListReader eventList;  // +0x38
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
typedef char Animation__ModelAnimation_off_isOverride[offsetof(Animation::ModelAnimation, isOverride) == 0x2C ? 1 : -1];
typedef char Animation__ModelAnimation_off_isAdditive[offsetof(Animation::ModelAnimation, isAdditive) == 0x2D ? 1 : -1];
typedef char Animation__ModelAnimation_off_isLoaded[offsetof(Animation::ModelAnimation, isLoaded) == 0x2E ? 1 : -1];
typedef char Animation__ModelAnimation_off_animationResource
    [offsetof(Animation::ModelAnimation, animationResource) == 0x30 ? 1 : -1];
typedef char
    Animation__ModelAnimation_off_eventResource[offsetof(Animation::ModelAnimation, eventResource) == 0x34 ? 1 : -1];
typedef char Animation__ModelAnimation_off_eventList[offsetof(Animation::ModelAnimation, eventList) == 0x38 ? 1 : -1];
typedef char Animation__ModelAnimation_off_tracks[offsetof(Animation::ModelAnimation, tracks) == 0x48 ? 1 : -1];
