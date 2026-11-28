#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"

namespace ECBase
{
class ECString;
}
namespace EC
{
namespace Cutscene
{
class Actor;
class Curve;
} // namespace Cutscene
} // namespace EC
namespace Gff4
{
class Block;
class StructReader;
} // namespace Gff4
namespace Graphics
{
class ISceneInstance;
}
class Conversation;
class CCObject;
class CCArea;

// The cutscene player. A class (BindRecord is nested in it); size 0x250
// (operator new in Conversation::MakeLineCutscene 0x007F09D2), no vftable.
// Offsets from the address library's structs.csv; members not used by
// decompiled code yet, or whose string/container type is not settled, are kept
// as bytes at their offsets.
class CutscenePlayer
{
  public:
    // One object bound to a cutscene actor. Size 0x4C (operator new in
    // BindObjectToActor 0x007E3133). The copy constructor and the byte-wise
    // assignment are the out-of-line members src/Conversation/BindRecord.cpp
    // defines.
    struct BindRecord
    {
        // The record's three vectors are copied float by float (fld/fstp,
        // BindRecord's copy constructor 0x007D7080 and its assignment 0x007D7100),
        // which a plain Vector3's member-wise copy (integer moves) does not
        // produce.
        struct Float3
        {
            float x, y, z;
            Float3()
            {
            }
            Float3(const Float3 &o)
            {
                x = o.x;
                y = o.y;
                z = o.z;
            }
        };
        BindRecord(const BindRecord *src); // 0x007D7080
        void *operator=(void *src);        // 0x007D7100: assigns from the raw record at
                                           // src (the names last)
        unsigned int objectId;             // +0x00
        Float3 position;                   // +0x04
        Float3 facing;                     // +0x10
        Float3 finalPos;                   // +0x1C
        Quaternion finalOri;               // +0x28
        bool putBack;                      // +0x38
        char pad39[3];
        ECBase::ECDynArray<ECBase::ECString> animationTreeNames; // +0x3C (AppendEntryNames fills it)
    };

    // 0x007E26E0, ret 4: the name is assigned to the string at +0x2C
    // (ECString::operator=) and looked up with Resources::Find.
    // GameModeCutsceneData::Create 0x00692150 news 0x250 bytes and calls it.
    CutscenePlayer(const ECBase::ECString &name); // 0x007E26E0
    CutscenePlayer(Gff4::StructReader *gff4Struct,
                   const ECBase::ECString &name); // 0x007E2A70
    // 0x007E10A0: out of line (11 callers; no vftable, so no deleting
    // destructor).
    ~CutscenePlayer(); // 0x007E10A0
    void Load(Gff4::StructReader *gff4Struct, bool loadResources);

    void SetBlockingLoad(unsigned char value);    // 0x007CD010
    void SetStageAtCurrentLocation(bool value);   // 0x007CD030
    void SetStageSpeaker(unsigned int speakerId); // 0x007CD040

    bool IsObjectBound(unsigned int objectId); // 0x007D05B0
    // 0x007D2AA0, ret 4: the tag's length is read at +0x14 and the tag passed to
    // CCArea::FindNearestNamedEntry; GameModeLoading's area steps (0x006C8EF0)
    // pass EclipseGame's stage ECString.
    bool SetStageByTag(const ECBase::ECString &tag);  // 0x007D2AA0
    bool GetStageBounds(void *outMin, void *outMax);  // 0x007D2CA0
    float *SampleLodPosition(float *out, float time); // 0x007D2CF0
    // 0x007E3390, ret 0xC: binds the object to the actor of that tag
    // (ScriptCommand::LOADCUTSCENE 0x0066D230 passes an ECString copy of each
    // string of its first array, the id from the second, and true).
    bool BindObjectIdToActorByTag(const ECBase::ECString &tag, int objectId,
                                  bool putBack);        // 0x007E3390
    void *FindConversationParticipant(unsigned int id); // 0x007CD120
    bool IsFinished();                                  // 0x007CD290
    void SetStage(void *position, void *orientation);   // 0x007CDC40
    void GetCameraView(void *outPosition, void *outOrientation,
                       float *outFov); // 0x007CDC90
    EC::Cutscene::Actor *FindActorJumpedToPlaceAt(const ECBase::ECString &tag,
                                                  float time);        // 0x007D0360
    EC::Cutscene::Actor *FindActorById(int actorId);                  // 0x007D0470
    EC::Cutscene::Actor *FindActorByTag(const ECBase::ECString &tag); // 0x007D0510
    // 0x007E30B0, ret 0xC: binds the object to the actor with that id (a new
    // BindRecord stored on the actor and appended to bindRecords; an object with
    // neither placeable nor creature gets the "tools_null" model resource
    // instead).
    bool BindObjectToActor(int actorId, CCObject *object,
                           bool putBack); // 0x007E30B0
    bool BindObjectIdToActor(int actorId, int objectId,
                             bool putBack);        // 0x007E3330
    unsigned int ResolveTag(void *tag, int index); // 0x007CD0A0
    void BindObject(CCObject *object);             // 0x007CF390
    void UnbindObject(void *obj);                  // 0x007CF3D0
    ECBase::ECString GetEndScript();               // 0x00691CF0
    char AreResourcesLoaded();                     // 0x007D7D50
    void MoveHenchmanActorsToEnd();
    void MoveCrustActorsToEnd();         // 0x007D80A0
    void UpdateLodPositions(float time); // 0x007D3A10
    void CollectStepTimes(float prevTime,
                          std::vector<float> &outTimes);        // 0x007DA0F0
    void *AddActor(void *gff4Struct);                           // 0x007E0D20
    void SortActors();                                          // 0x007E2D70
    void SetView(void *position, void *orientation, float fov); // 0x007CD050
    void Step(float dt, bool playAll);                          // 0x007DD4C0
    bool Start();                                               // 0x007CD0D0
    void Skip();                                                // 0x007CD0F0
    bool SeekToNextSkipMarker();                                // 0x007CF2E0
    bool Update(float dt);                                      // 0x007E3D30
    __forceinline BindRecord &GetBindRecord(unsigned int i)
    { // inline in Update
        if (i < bindRecords.size())
            return bindRecords.RawFirst()[i];
        return ECBase::ECDynArray<BindRecord>::s_default;
    }
    bool LoadSoundProject(const ECBase::ECString &name); // 0x007D8140
    void ApplyHenchmanActions();                         // 0x007DF120

    CCArea *area;      // +0x000
    float fps;         // +0x004
    float runTime;     // +0x008
    float clock;       // +0x00C
    float accumulator; // +0x010 (SeekToNextSkipMarker 0x007CF2E0 compares the
                       // skip markers with it)
    int lastFrame;     // +0x014
    bool ended;        // +0x018
    char unk019[3];
    Graphics::ISceneInstance *scene;            // +0x01C
    Graphics::ISceneInstance *savedScene;       // +0x020
    float savedShadowRangeSq;                   // +0x024
    bool lightOcclusion;                        // +0x028
    char unk029[3];                             // +0x029
    ECBase::ECString name;                      // +0x02C (constructor 0x007E26E0 builds it with
                                                // ECString's default constructor 0x004C0D90 at
                                                // 0x007E2742 and assigns the name argument)
    ECBase::ECString stageResRef;               // +0x048 (Load 0x007E1A8C assigns it from field
                                                // 5017; SetStage tests its length)
    char unk064[0x70 - 0x64];                   // +0x064 nothing proven
    Math::Vector4f viewPosition;                // +0x070 (SetView 0x007CD05F movaps)
    Quaternion viewOrientation;                 // +0x080 (SetView; the constructor stores
                                                // identity at 0x007E2769..0x007E277D)
    float viewFov;                              // +0x090 (SetView 0x007CD089; the constructor stores 45.0)
    int state;                                  // +0x094: 2 in the constructor, 0 after Load, 6 when Load fails
    unsigned char unk98;                        // +0x098 (Update 0x007E3D30 case 2 tests it)
    unsigned char flags;                        // +0x099 (Update tests 2 and 4)
    char unk09A[0xA0 - 0x9A];                   // +0x09A
    Math::Vector4f stagePosition;               // +0x0A0 (SetStage 0x007CDC55 movaps)
    Quaternion stageOrientation;                // +0x0B0 (SetStage 0x007CDC5E..)
    void *stageResource;                        // +0x0C0 a Resources handle (4 bytes; not included here:
                                                // Resources.h conflicts with private copies;
                                                // SetStageByTag 0x007D2C1E; the constructor clears the
                                                // handle, Stub::ClearDword_0x0 at 0x007E27D1)
    void *stageData;                            // +0x0C4 (SetStageByTag 0x007D2C5A: the resource's data
                                                // pointer; GetStageBounds compares its first word with the
                                                // GFF magic)
    unsigned int stageSize;                     // +0x0C8 (SetStageByTag 0x007D2C60: the resource's size)
    ECBase::ECString endScript;                 // +0x0CC (Load 0x007E1B5D assigns it from field
                                                // 5001; the constructor 0x007E27ED builds it)
    int speakingLines;                          // +0x0E8
    ECBase::ECDynArray<BindRecord> bindRecords; // +0x0EC (its s_default 0x00C117B8)
    char usedObjectIds[0x10];                   // +0x0FC vector of object ids (type not settled: a
                                                // std::vector<unsigned> member here instantiates
                                                // the vector before files that specialise it;
                                                // Actor::Bind casts)
    char unk10C[0x110 - 0x10C];                 // +0x10C
    bool holdAtEnd;                             // +0x110
    bool yieldWhileBinding;                     // +0x111
    char unk112[2];
    int warmUp;            // +0x114
    bool field_0x118;      // +0x118 (Update 0x007E3D30 case 5 tests it)
    bool playedThrough;    // +0x119 (Skip 0x007CD110 sets it, Start 0x007CD0E1
                           // clears it)
    bool showLoadingScene; // +0x11A
    union {
        unsigned char unk11B[2]; // +0x11B
        struct
        {
            bool animSoundEvents;      // +0x11B (Load 0x007E20E1 from field 5012;
                                       // DispatchMappedCreatureAnimationSounds tests it;
                                       // the constructor sets 1)
            bool playUntilVoCompletes; // +0x11C (Load 0x007E210A from field 5018;
                                       // IsFinished 0x007CD29C tests it)
        };
    };
    bool stageAtCurrentLocation;                         // +0x11D
    unsigned char field_0x11e;                           // +0x11E
    char unk11F;                                         // +0x11F
    unsigned int stageSpeakerId;                         // +0x120 (SetStageSpeaker 0x007CD044 stores it)
    ECBase::ECString animatic;                           // +0x124 (Update: the movie name, ".bik" appended)
    int blendtree[7];                                    // +0x140 (Actor::Bind passes its address to
                                                         // AddAnimationTree)
    std::wstring blendtreeName;                          // +0x15C (Load 0x007E1BEA: Left(blendtree, length - 4))
    int unk178;                                          // +0x178
    int henchmanCounter;                                 // +0x17C
    Math::Vector4f conversationTurnOffset;               // +0x180 (MakeLineCutscene 0x007F0B20
                                                         // movaps from Conversation +0x80; the
                                                         // constructor zeroes x, y, z)
    ECBase::ECDynArray<float> skipMarkers;               // +0x190 (ActionSkipMarker::ActionSkipMarker 0x007DCCCD adds
                                                         // its start time)
    ECBase::ECDynArray<ECBase::ECString> soundProjects;  // +0x1A0 (constructor 0x007E28C6 calls
                                                         // ECDynArray<ECString>(unsigned) 0x0040D670;
                                                         // LoadSoundProject 0x007D815C push_back)
    float jumpTarget;                                    // +0x1B0 (SeekToNextSkipMarker sets it)
    bool skipped;                                        // +0x1B4
    char unk1B5[3];                                      // +0x1B5
    char preloads[0x10];                                 // +0x1B8 ECDynArray of SynchSafePointers (constructor
                                                         // 0x007E28E5 calls 0x00577F50; Load 0x007E1CDD pushes
                                                         // the FindNoWait handles; element type unnamed in the
                                                         // library)
    ECBase::ECDynArray<EC::Cutscene::Actor *> actors;    // +0x1C8 (AddActor 0x007E0D84 push_back)
    EC::Cutscene::Actor *cameraActor;                    // +0x1D8
    ECBase::ECDynArray<EC::Cutscene::Curve *> lodCurves; // +0x1DC (Load 0x007E1EBD resizes it and fills it with new
                                                         // Curve, operator new 0x2C)
    char unk1EC[4];                                      // +0x1EC
    Math::Vector4f lodOriginPos;                         // +0x1F0 (Load 0x007E1FB0 movaps;
                                                         // SampleLodPosition 0x007D2E29)
    Quaternion lodOriginOri;                             // +0x200 (Load 0x007E1FD3..0x007E1FFA; the default
                                                         // is UnitW)
    ECBase::ECString henchmanTag;                        // +0x210 (BindObjectToActor 0x007E30B0 compares
                                                         // an object's tag with it)
    EC::Cutscene::Actor *henchmanActor;                  // +0x22C (BindObjectToActor 0x007E31C9)
    unsigned int *henchmanActions;                       // +0x230 the henchman action list (three
                                                         // words, Load 0x007E2032..0x007E2042)
    Gff4::Block *henchmanActions1;                       // +0x234
    unsigned int henchmanActions2;                       // +0x238
    Conversation *conversation;                          // +0x23C (Conversation::MakeLineCutscene 0x007F0B0D)
    int lineId;                 // +0x240 (MakeLineCutscene 0x007F0B13; the constructor sets -1,
                                // 0x007E2976)
    unsigned int ownerId;       // +0x244 (MakeLineCutscene 0x007F0B07; ResolveTag
                                // 0x007CD0AA reads it; the constructor sets -1)
    char unk248[0x250 - 0x248]; // +0x248
};
typedef char CutscenePlayer_size_check[sizeof(CutscenePlayer) == 0x250 ? 1 : -1];
