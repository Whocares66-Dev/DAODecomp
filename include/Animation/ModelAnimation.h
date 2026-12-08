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
namespace Gff4
{
class Field;
}
namespace Gff4
{
class GenericRef;
}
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
// keeps the rows in clipKeyCursors): the matching node's key track (ModelAnimationNode::GetKeys
// 0x00818630, the node's +0x10), or 0, and its key cursor.
struct TrackCursor
{
    // only the key pointer: the array's count constructor 0x0054C810 and resize
    // 0x0054C880 pass a default row whose second word is left unset
    TrackCursor() : keys(0)
    {
    }
    ~TrackCursor()
    {
    }
    // The node's KeyTrack (BindTracks stores ModelAnimationNode::GetKeys). Untyped while the track samplers
    // that run on it (0x00811330, 0x008118D0, 0x00811A60, 0x00811B20) are declared on other classes.
    void *keys;
    unsigned short key;
};

class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint
{
  public:
    void BindTracks(const ECBase::ECDynArray<GraphicsStructures::ExportValue> &exportValues,
                    TrackCursor *cursors); // 0x008164C0
    int SweepEvents(unsigned int owner, const wchar_t *name, double dt, double from, double to, float notifyTime,
                    int startIndex, bool looping, bool emit);                // 0x00815990
    int FindEventIndex(double t);                                            // 0x00815EE0
    Gff4::GenericRef *MakeTrackRef(Gff4::GenericRef *out, Gff4::Field *arg); // 0x00815800
    // VC8 passes a hidden most-derived argument for the virtual base.
    ModelAnimation(Resources *res1, Resources *res2);        // 0x00816770
    void Load();                                             // 0x00815FB0
    virtual ~ModelAnimation();                               // 0x00816870; slot 0, 0x00816960 (scalar deleting
                                                             // destructor)
    virtual void GetMemoryFootprint(int *bytes, int *other); // slot 1, 0x008158E0

    float clipLength;            // +0x8
    ECBase::ECString name;       // +0xC
    int overridePriority;        // +0x28
    bool isOverride;             // +0x2C
    bool isAdditive;             // +0x2D
    unsigned char isLoaded;      // +0x2E
    unsigned char ignoreScale;   // +0x2F (GFF AnimationIgnoreScale; CollectActiveClips 0x00814AC6:
                                 // 1 = play translation keys unscaled instead of scaling by animationScale)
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
typedef char Animation__TrackCursor_size[sizeof(Animation::TrackCursor) == 8 ? 1 : -1];
typedef char Animation__TrackCursor_key[offsetof(Animation::TrackCursor, key) == 4 ? 1 : -1];
