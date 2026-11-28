#include "Resources.h"
#include "EclipseGame.h"
#include "Gff4/ImageView.h"
#include "ResourceHandle.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)

extern float g_shadowRangeOverrideSq;
extern unsigned int DAT_00AF046C;
class CCArea;
class Conversation;
namespace Gff4
{
class StructReader;
}
namespace Graphics
{
class ISceneInstance;
}
#include "ECBase/ECDynArray.h"
namespace EC
{
namespace Cutscene
{
class Actor;
class Curve;
} // namespace Cutscene
} // namespace EC
// Initialize the position components without changing the homogeneous
// component.
__forceinline float InitializePosition(Math::Vector4f &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
    return 0;
}
class CutscenePlayer
{
  public:
    struct BindRecord
    {
        char pad[0x3C];
        ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
    };
    CutscenePlayer(const ECBase::ECString &resourceName);
    void Load(Gff4::StructReader *, bool);
    CCArea *area;
    float fps, runTime, clock, accumulator;
    int lastFrame;
    bool ended;
    Graphics::ISceneInstance *scene, *savedScene;
    float savedShadowRangeSq;
    bool lightOcclusion;
    ECBase::ECString unk2C, stageResRef;
    __declspec(align(16)) Math::Vector4f viewPosition;
    Quaternion viewOrientation;
    float viewFov;
    int state;
    unsigned char unk98, flags;
    __declspec(align(16)) Math::Vector4f stagePosition;
    Quaternion stageOrientation;
    Resources field0xC0;
    void *stageData;
    unsigned int stageSize;
    ECBase::ECString endScript;
    int speakingLines;
    ECBase::ECDynArray<BindRecord> bindRecords;
    ECBase::ECDynArray<unsigned int> usedObjectIds;
    Resources unk10C;
    bool holdAtEnd, yieldWhileBinding;
    int warmUp;
    bool unk118, playedThrough, showLoadingScene, animSoundEvents, playUntilVoCompletes, stageAtCurrentLocation, unk11E;
    unsigned int stageSpeakerId;
    ECBase::ECString animatic, blendtree, blendtreeName;
    int unk178, henchmanCounter;
    __declspec(align(16)) Math::Vector4f conversationTurnOffset;
    ECBase::ECDynArray<float> skipMarkers;
    ECBase::ECDynArray<ECBase::ECString> soundProjects;
    float jumpTarget;
    bool skipped;
    ECBase::ECDynArray<ResourceHandle> preloads;
    ECBase::ECDynArray<EC::Cutscene::Actor *> actors;
    EC::Cutscene::Actor *cameraActor;
    ECBase::ECDynArray<EC::Cutscene::Curve *> lodCurves;
    __declspec(align(16)) Math::Vector4f lodOriginPos;
    Quaternion lodOriginOri;
    ECBase::ECString henchmanTag;
    EC::Cutscene::Actor *henchmanActor;
    struct
    {
        unsigned int *entries;
        unsigned int data, size;
        __forceinline void Clear()
        {
            entries = 0;
            data = 0;
            size = 0;
        }
    } henchmanActions;
    Conversation *conversation;
    int lineId;
    unsigned int ownerId;
};

struct ImageData
{
    unsigned int *data;
    unsigned int size;
};
__forceinline bool ValidImage(const ImageData &image)
{
    return image.data && image.size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456;
}

// FUNCTION: 0x007E26E0
CutscenePlayer::CutscenePlayer(const ECBase::ECString &resourceName)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), unk2C(), stageResRef(),
      viewOrientation(InitializePosition(viewPosition), 0, 0, 1), viewFov(45.0f), state(2), unk98(0), flags(0),
      stageOrientation(InitializePosition(stagePosition), 0, 0, 1), field0xC0(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), unk10C(), holdAtEnd(false),
      yieldWhileBinding(true), unk118(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      unk11E(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((unsigned int)InitializePosition(conversationTurnOffset)), soundProjects(), jumpTarget(0.0f),
      skipped(false), preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri(InitializePosition(lodOriginPos), 0, 0, 1), henchmanTag(), henchmanActor(0)
{
    henchmanActions.Clear();
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->unk254 != 0.0f)
        {
            fps = EclipseGame::Get()->unk254;
        }
    }
    unk2C = resourceName;
    unk10C = Resources::Find((void *)&resourceName, DAT_00AF046C);
    if (!unk10C.resource)
    {
        *(volatile int *)&state = 6;
        return;
    }
    unsigned int size = unk10C.Size();
    unsigned int *data = (unsigned int *)unk10C.Data();
    ImageData image;
    image.data = data;
    image.size = size;
    if (!ValidImage(image))
    {
        state = 6;
        return;
    }
    int reader[4];
    ((Gff4::ImageView *)&image)->GetRootStructReader(reader);
    Load((Gff4::StructReader *)reader, true);
}
