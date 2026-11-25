#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
class CCArea;
class Conversation;
class Resource;
namespace Gff4 {
class StructReader;
}
namespace Graphics { class ISceneInstance; }
namespace EC { namespace Cutscene { class Actor; class Curve; } }

extern float g_shadowRangeOverrideSq;

namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count = 0);
    ~vector();
    int unk[4];
};
}



__forceinline void InitializePosition(Math::Vector4f& v) {
    v.x = 0; v.y = 0; v.z = 0;
}

class CutscenePlayer {
public:
    struct BindRecord;

    CutscenePlayer(Gff4::StructReader* gff4Struct, const ECBase::ECString& name);
    void Load(Gff4::StructReader* gff4Struct, bool loadResources);

    CCArea* area;
    float fps;
    float runTime;
    float clock;
    float accumulator;
    int lastFrame;
    bool ended;
    Graphics::ISceneInstance* scene;
    Graphics::ISceneInstance* savedScene;
    float savedShadowRangeSq;
    bool lightOcclusion;
    ECBase::ECString unk2C;
    ECBase::ECString stageResRef;
    __declspec(align(16)) Math::Vector4f viewPosition;
    Quaternion viewOrientation;
    float viewFov;
    int state;
    unsigned char unk98;
    unsigned char flags;
    __declspec(align(16)) Math::Vector4f stagePosition;
    Quaternion stageOrientation;
    Resources field0xC0;
    void* stageData;
    unsigned int stageSize;
    ECBase::ECString endScript;
    int speakingLines;
    std::vector<BindRecord> bindRecords;
    std::vector<unsigned int> usedObjectIds;
    Resources unk10C;
    bool holdAtEnd;
    bool yieldWhileBinding;
    int warmUp;
    bool unk118;
    bool playedThrough;
    bool showLoadingScene;
    bool animSoundEvents;
    bool playUntilVoCompletes;
    bool stageAtCurrentLocation;
    bool unk11E;
    unsigned int stageSpeakerId;
    ECBase::ECString animatic;
    ECBase::ECString blendtree;
    ECBase::ECString blendtreeName;
    int unk178;
    int henchmanCounter;
    __declspec(align(16)) Math::Vector4f conversationTurnOffset;
    std::vector<float> skipMarkers;
    std::vector<ECBase::ECString> soundProjects;
    float jumpTarget;
    bool skipped;
    std::vector<ResourceHandle> preloads;
    std::vector<EC::Cutscene::Actor*> actors;
    EC::Cutscene::Actor* cameraActor;
    std::vector<EC::Cutscene::Curve*> lodCurves;
    __declspec(align(16)) Math::Vector4f lodOriginPos;
    Quaternion lodOriginOri;
    ECBase::ECString henchmanTag;
    EC::Cutscene::Actor* henchmanActor;
    struct {
        unsigned int* entries;
        unsigned int image[2]; // The action table stores only the image prefix.
        __forceinline void Clear() {
            entries = 0;
            reinterpret_cast<Gff4::ImageView*>(image)->unk0 = 0;
            reinterpret_cast<Gff4::ImageView*>(image)->unk4 = 0;
        }
    } henchmanActions;
    Conversation* conversation;
    int lineId;
    unsigned int ownerId;
};

// FUNCTION: 0x007E2A70
CutscenePlayer::CutscenePlayer(Gff4::StructReader* gff4Struct, const ECBase::ECString& name)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f),
      lastFrame(0), ended(false), scene(0), savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq),
      lightOcclusion(false), unk2C(), stageResRef(),
      viewOrientation((InitializePosition(viewPosition), 0), 0, 0, 1),
      viewFov(45.0f), state(2), unk98(0), flags(0),
      stageOrientation((InitializePosition(stagePosition), 0), 0, 0, 1),
      field0xC0(), stageData(0), stageSize(0), endScript(),
      speakingLines(0), bindRecords(), usedObjectIds(), unk10C(),
      holdAtEnd(false), yieldWhileBinding(true), unk118(false), playedThrough(false),
      showLoadingScene(true), animSoundEvents(true), unk11E(false),
      animatic(), blendtree(), blendtreeName(),
      unk178(0), henchmanCounter(0),
      skipMarkers((InitializePosition(conversationTurnOffset), 0)), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri((InitializePosition(lodOriginPos), 0), 0, 0, 1),
      henchmanTag(), henchmanActor(0)
{
    henchmanActions.Clear();
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0) {
        if (reinterpret_cast<float*>(EclipseGame::Get())[0x254 / 4] != 0.0f) {
            fps = reinterpret_cast<float*>(EclipseGame::Get())[0x254 / 4];
        }
    }
    unk2C = name;
    Load(gff4Struct, true);
}
