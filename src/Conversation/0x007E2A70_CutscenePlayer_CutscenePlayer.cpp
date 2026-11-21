#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
class CCArea;
class Conversation;
class Resource;
namespace Gff4 {
class StructReader;
struct ImageView {
    unsigned char* data;
    unsigned int size;
};
}
namespace Graphics { class ISceneInstance; }
namespace EC { namespace Cutscene { class Actor; class Curve; } }

extern float g_shadowRangeOverrideSq;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
    int unk[7];
};

template<class T>
class vector {
public:
    vector(unsigned int count = 0);
    ~vector();
    int unk[4];
};
}



class Resources {
public:
    Resources();
    ~Resources();
    Resource* resource;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    int pad254[0x254 / 4];
    float unk254;
};

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    __forceinline Vector4f() : x(0), y(0), z(0) {}
};
}
struct Quaternion {
    float x, y, z, w;
    __forceinline Quaternion() : x(0), y(0), z(0), w(1) {}
};
class CutscenePlayer {
public:
    struct BindRecord;

    CutscenePlayer(Gff4::StructReader* gff4Struct, const std::wstring& name);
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
    std::wstring unk2C;
    std::wstring stageResRef;
    Math::Vector4f viewPosition;
    Quaternion viewOrientation;
    float viewFov;
    int state;
    unsigned char unk98;
    unsigned char flags;
    Math::Vector4f stagePosition;
    Quaternion stageOrientation;
    Resources field0xC0;
    void* stageData;
    unsigned int stageSize;
    std::wstring endScript;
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
    std::wstring animatic;
    std::wstring blendtree;
    std::wstring blendtreeName;
    int unk178;
    int henchmanCounter;
    Math::Vector4f conversationTurnOffset;
    std::vector<float> skipMarkers;
    std::vector<std::wstring> soundProjects;
    float jumpTarget;
    bool skipped;
    std::vector<ResourceHandle> preloads;
    std::vector<EC::Cutscene::Actor*> actors;
    EC::Cutscene::Actor* cameraActor;
    std::vector<EC::Cutscene::Curve*> lodCurves;
    Math::Vector4f lodOriginPos;
    Quaternion lodOriginOri;
    std::wstring henchmanTag;
    EC::Cutscene::Actor* henchmanActor;
    struct {
        unsigned int* entries;
        Gff4::ImageView image;
        __forceinline void Clear() {
            entries = 0;
            image.data = 0;
            image.size = 0;
        }
    } henchmanActions;
    Conversation* conversation;
    int lineId;
    unsigned int ownerId;
};

// FUNCTION: 0x007E2A70
CutscenePlayer::CutscenePlayer(Gff4::StructReader* gff4Struct, const std::wstring& name)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f),
      lastFrame(0), ended(false), scene(0), savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq),
      lightOcclusion(false), unk2C(), stageResRef(),
      viewPosition(), viewOrientation(),
      viewFov(45.0f), state(2), unk98(0), flags(0),
      stagePosition(), stageOrientation(),
      field0xC0(), stageData(0), stageSize(0), endScript(),
      speakingLines(0), bindRecords(), usedObjectIds(), unk10C(),
      holdAtEnd(false), yieldWhileBinding(true), unk118(false), playedThrough(false),
      showLoadingScene(true), animSoundEvents(true), unk11E(false),
      animatic(), blendtree(), blendtreeName(),
      unk178(0), henchmanCounter(0),
      conversationTurnOffset(),
      skipMarkers(), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginPos(), lodOriginOri(),
      henchmanTag(), henchmanActor(0)
{
    henchmanActions.Clear();
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->unk254 != 0.0f) {
            fps = EclipseGame::Get()->unk254;
        }
    }
    unk2C = name;
    Load(gff4Struct, true);
}
