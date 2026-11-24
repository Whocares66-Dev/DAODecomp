#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"

namespace ECBase { class ECString; }
namespace EC { namespace Cutscene { class Actor; } }
namespace Gff4 { class Block; }
namespace Graphics { class ISceneInstance; }
class Conversation;
class CCObject;
class CCArea;

// The cutscene player. A class (BindRecord is nested in it); size 0x250 (operator new in Conversation::MakeLineCutscene
// 0x007F09D2), no vftable. Offsets from the address library's structs.csv; members not used by decompiled code yet, or
// whose string/container type is not settled, are kept as bytes at their offsets.
class CutscenePlayer {
public:
    // One object bound to a cutscene actor. Size 0x4C (operator new in BindObjectToActor 0x007E3133). The copy
    // constructor and the byte-wise assignment are the out-of-line members src/Conversation/BindRecord.cpp defines.
    struct BindRecord {
        // The record's three vectors are copied float by float (fld/fstp, BindRecord's copy constructor 0x007D7080 and
        // its assignment 0x007D7100), which a plain Vector3's member-wise copy (integer moves) does not produce.
        struct Float3 {
            float x, y, z;
            Float3() {}
            Float3(const Float3& o) { x = o.x; y = o.y; z = o.z; }
        };
        BindRecord(const BindRecord* src);  // 0x007D7080
        void* operator=(void* src);         // 0x007D7100: assigns from the raw record at src (the names last)
        unsigned int objectId;        // +0x00
        Float3 position;             // +0x04
        Float3 facing;               // +0x10
        Float3 finalPos;             // +0x1C
        Quaternion finalOri;          // +0x28
        bool putBack;                 // +0x38
        char pad39[3];
        ECBase::ECDynArray<ECBase::ECString> animationTreeNames;  // +0x3C (AppendEntryNames fills it)
    };

    // 0x007E26E0, ret 4: the name is assigned to the string at +0x2C (ECString::operator=) and looked up with
    // Resources::Find. GameModeCutsceneData::Create 0x00692150 news 0x250 bytes and calls it.
    CutscenePlayer(const ECBase::ECString& name);
    // 0x007E10A0: out of line (11 callers; no vftable, so no deleting destructor).
    ~CutscenePlayer();

    bool IsObjectBound(unsigned int objectId);  // 0x007D05B0
    // 0x007D2AA0, ret 4: the tag's length is read at +0x14 and the tag passed to CCArea::FindNearestNamedEntry;
    // GameModeLoading's area steps (0x006C8EF0) pass EclipseGame's stage ECString.
    bool SetStageByTag(const ECBase::ECString& tag);
    // 0x007E3390, ret 0xC: binds the object to the actor of that tag (ScriptCommand::LOADCUTSCENE 0x0066D230 passes
    // an ECString copy of each string of its first array, the id from the second, and true).
    bool BindObjectIdToActorByTag(const ECBase::ECString& tag, int objectId, bool putBack);
    EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time);  // 0x007D0360
    EC::Cutscene::Actor* FindActorById(int actorId);                                        // 0x007D0470
    // 0x007E30B0, ret 0xC: binds the object to the actor with that id (a new BindRecord stored on the actor and appended
    // to bindRecords; an object with neither placeable nor creature gets the "tools_null" model resource instead).
    bool BindObjectToActor(int actorId, CCObject* object, bool putBack);
    unsigned int ResolveTag(void* tag, int index);  // Actor::Bind 0x007E36B0
    void BindObject(CCObject* object);              // Actor::Bind
    char AreResourcesLoaded();                      // Update 0x007E3D30
    void MoveHenchmanActorsToEnd();
    void MoveCrustActorsToEnd();
    void UpdateLodPositions(float time);
    void SortActors();
    void SetView(void* position, void* orientation, float fov);
    void Step(float dt, bool playAll);
    void Skip();
    bool Update(float dt);
    __forceinline BindRecord& GetBindRecord(unsigned int i) {  // inline in Update 0x007E3D30
        if (i < bindRecords.size()) return bindRecords.RawFirst()[i];
        return ECBase::ECDynArray<BindRecord>::s_default;
    }
    bool LoadSoundProject(const std::wstring& name);                                        // 0x007D8140
    void ApplyHenchmanActions();                                                            // 0x007DF120

    CCArea* area;                     // +0x000
    float fps;                        // +0x004
    float runTime;                    // +0x008
    float clock;                      // +0x00C
    float accumulator;                // +0x010 (SeekToNextSkipMarker 0x007CF2E0 compares the skip markers with it)
    int lastFrame;                    // +0x014
    bool ended;                       // +0x018
    char unk019[3];
    Graphics::ISceneInstance* scene;  // +0x01C
    Graphics::ISceneInstance* savedScene;  // +0x020
    float savedShadowRangeSq;         // +0x024
    bool lightOcclusion;              // +0x028
    char unk029[0x94 - 0x29];         // +0x029 (view, ... see structs.csv)
    int state;                        // +0x094: 2 in the constructor, 0 after Load, 6 when Load fails
    unsigned char unk98;              // +0x098 (Update 0x007E3D30 case 2 tests it)
    unsigned char flags;              // +0x099 (Update tests 2 and 4)
    char unk09A[0xA0 - 0x9A];         // +0x09A
    Math::Vector4f stagePosition;     // +0x0A0 (SetStage 0x007CDC55 movaps)
    Quaternion stageOrientation;      // +0x0B0 (SetStage 0x007CDC5E..)
    char unk0C0[0xE8 - 0xC0];         // +0x0C0 (stage resource, end script)
    int speakingLines;                // +0x0E8
    ECBase::ECDynArray<BindRecord> bindRecords;  // +0x0EC (its s_default 0x00C117B8)
    char usedObjectIds[0x10];         // +0x0FC vector of object ids (type not settled: a std::vector<unsigned> member here
                                      // instantiates the vector before files that specialise it; Actor::Bind casts)
    char unk10C[0x110 - 0x10C];       // +0x10C
    bool holdAtEnd;                   // +0x110
    bool yieldWhileBinding;           // +0x111
    char unk112[2];
    int warmUp;                       // +0x114
    bool field_0x118;                 // +0x118 (Update 0x007E3D30 case 5 tests it)
    bool playedThrough;               // +0x119 (Skip 0x007CD110 sets it, Start 0x007CD0E1 clears it)
    bool showLoadingScene;            // +0x11A
    char unk11B[2];                   // +0x11B (animSoundEvents, playUntilVoCompletes, ...)
    bool stageAtCurrentLocation;      // +0x11D
    unsigned char field_0x11e;        // +0x11E
    char unk11F[0x124 - 0x11F];       // +0x11F (stage speaker)
    ECBase::ECString animatic;        // +0x124 (Update: the movie name, ".bik" appended)
    int blendtree[7];                 // +0x140 (Actor::Bind passes its address to AddAnimationTree)
    std::wstring blendtreeName;       // +0x15C (Load 0x007E1BEA: Left(blendtree, length - 4))
    int unk178;                       // +0x178
    int henchmanCounter;              // +0x17C
    char unk180[0x190 - 0x180];       // +0x180 (turn offset)
    ECBase::ECDynArray<float> skipMarkers;  // +0x190 (ActionSkipMarker::ActionSkipMarker 0x007DCCCD adds its start time)
    char unk1A0[0x1B0 - 0x1A0];       // +0x1A0 (sound projects)
    float jumpTarget;                 // +0x1B0 (SeekToNextSkipMarker sets it)
    bool skipped;                     // +0x1B4
    char unk1B5[0x1C8 - 0x1B5];       // +0x1B5 (preloads)
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;  // +0x1C8 (AddActor 0x007E0D84 push_back)
    EC::Cutscene::Actor* cameraActor;  // +0x1D8
    char unk1DC[0x210 - 0x1DC];       // +0x1DC (LOD curves, origin)
    ECBase::ECString henchmanTag;     // +0x210 (BindObjectToActor 0x007E30B0 compares an object's tag with it)
    EC::Cutscene::Actor* henchmanActor;  // +0x22C (BindObjectToActor 0x007E31C9)
    unsigned int* henchmanActions;    // +0x230 the henchman action list (three words, Load 0x007E2032..0x007E2042)
    Gff4::Block* henchmanActions1;    // +0x234
    unsigned int henchmanActions2;    // +0x238
    Conversation* conversation;       // +0x23C (Conversation::MakeLineCutscene 0x007F0B0D)
    char unk240[0x250 - 0x240];       // +0x240 (line id, owner id)
};
typedef char CutscenePlayer_size_check[sizeof(CutscenePlayer) == 0x250 ? 1 : -1];
