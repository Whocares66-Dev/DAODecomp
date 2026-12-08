#pragma once
#include "NoWinClassMacros.h"
#include "Math/Vector4f.h"
// CCArea: a loaded area (level). The one definition of the class.
//
// From the exe: RTTI bases and offsets CGameObject +0x0, CResARE +0x18,
// SEffectsHolder +0xCC, SmartData::SmartObject +0xD4 (the constructor
// 0x00688CB0 and copy constructor 0x0068C1E0 set the seven vftables:
// CCArea::vftable 0x00B0DE04 and _at_18/_at_cc/_at_d4/_at_dc/_at_f0/_at_f4);
// sizeof 0x6E8 (data/structs.csv). The bases' sizes from their headers put the
// first member of CCArea's own at +0x12C, as the exe has it.
//
// Virtual functions: the overrides the exe's tables show.
// - Primary table (CGameObject's 29 slots, no new ones): slot 0 destructor, 15
// AsEffectsHolder, 24 GetDebugString.
//   Slot 2 (0x0079AF30, folded "return this") overrides CGameObject's AsArea.
// - SEffectsHolder table (+0xCC): Get 8, GetObjectType 9, RunEventScript 10,
// GetObjectTimer 11, CreateVisualForEffect 15,
//   CreateVisual 16, RemoveVfx 17 (and slot 2, 0x00689A90 returning effectList:
//   EffectsHolder::GetEffectList).
// - SmartObject table (+0xD4): GetClassInfo 0, Clone 1, RegisterClass 2,
// RegisterMessageHandlers 3, destructor 4, and
//   slot 5, CCArea::CloneArea 0x0068CA40: the covariant Clone (CCArea* Clone,
//   below): Clone 0x0068CAC0 is the compiler return adjuster in slot 1, the
//   body is CloneArea in slot 5.
//
// Data members: the ones matched code proves and uses, at their offsets; the
// bytes between stay padding until a function proves them (dev:
// tools/classview.py CCArea lists every member seen so far).

#include <stddef.h>
#include <set>
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "CResARE.h"
#include "SEffectsHolder.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "Math/CollisionOutputParameter.h"
#include "ECBase/ECString.h"
#include "Core/ListQueue.h"
#include "LocString.h"
#include "Container12.h"
#include "ScriptVariableTable.h"
#include "Resources.h"

namespace Gff4
{
class RootedFile;
}
class IKDNode;
class EventListener;
class CCObject;
class CCPlayer;
class MovementPath;
class OnMinimapScaleChangedMessage;
class CScriptEvent;
struct CreatureTreeEntry
{
    class CCCreature *creature; // +0x00
    int flags;                  // +0x04
};
struct HitInfo;
class CWalkHitInfo;
class KDCreatureList;
class KDCreatureNode;
// An element of CCArea::pooledVfx: 12 bytes (StopVfxByKey 0x0067D110 divides
// the byte span by 12, 0x2AAAAAAB / sar 1); +0 the effect handle it passes to
// VfxManager::Find, +4 the key it compares (and resets to -1), +8 the free flag
// it sets.
struct PooledVfx
{
    unsigned int handle;
    int key;
    unsigned char free;
};
namespace Math
{
class Sphere;
}
class RoomMask;
class IRoomLayout;
class KDCreatureBranch;
class ECStackInt;
template <class T> class ECStack;
class ExploredAreaMap;
class ObjectTimer;
class CPhysicsTriggerReport;
class EffectList;
namespace Renderer
{
class FrameBufferEffects;
}
namespace Graphics
{
class ISceneInstance;
class Texture;
} // namespace Graphics
#include "Multithreading/SynchSafePointer.h"
namespace EC
{
class ChunkManager;
}
#include "Map.h"
#include "RoomDoorMap.h"
#include "StringMap.h"
#include "NamedHashMap.h"
#include <vector>
// The team map of an object type: Map<int,?> (GetTeam 0x0066E3D0 passes
// GetTeamMapForType's result to Map<int,?>::FindValue 0x005D0AB0); each value
// is a team's vector of objects (Core::MapEraseDeleteVector<int,?> 0x00680DE0
// deletes it). The members are an ECDynArray<void*> (RemoveObjectFromTeam
// 0x00687A8F calls ECDynArray<void*>::RemoveValue 0x004E9640 on one).
typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;
class OnMinimapScaleChangedMessage;
#include "CResRef.h"
#include "ResRef.h"
class CResRef;

class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject
{
    // bases at offsets: CGameObject +0x0, CResARE +0x18, SEffectsHolder +0xCC,
    // SmartData::SmartObject +0xD4
  public:
    void RemoveCreature(KDCreatureNode *node, CCCreature *creature); // 0x0067B4F0
    void RemoveFromCreatureTree(CCCreature *creature);               // 0x0067D0F0
    void WriteToSave();                                        // 0x00683C80
    void RestoreStateOnObjects();                              // 0x0067C0D0
    void GetReverbPresetAtPoint(float *point,
                                ECBase::ECString *outName); // 0x0067DCB0
    // CCCreature::SnapToGround 0x006B1790: a free spot near pos along dir / a
    // safe location around position
    int RequestPath(CCCreature *creature, const Math::Vector4f *target,
                    const Math::Vector4f *overrideStart); // 0x0073EA80
    int NearestFree(const Math::Vector4f *pos, const Math::Vector4f *dir, float radius, MovementPath *path,
                    int reachable, Math::Vector4f *out);
    int GetSafeLocation(const Math::Vector4f *position, float maxRadius, MovementPath *path, int reachable,
                        Math::Vector4f *out, bool snap, int creatureCheck, float minRadius);
    int RemoveObject(unsigned int objectId); // 0x0068B050

    // NOTE: 0x00707040 actually operates on a SharedCharacterStage* (writes
    // SharedCharacterStage::previousActiveArea at +0x6E8); kept on CCArea to
    // match DAOAddressLibrary.
    void ActivateSavingPrevious(); // 0x00707040
    unsigned char ActivateSoundByTag(const ECBase::ECString &tag,
                                     bool active); // 0x0067C230
    int AddObject(unsigned int id, int flag);      // 0x0068BF90
    void AddObjectToTeam(CGameObject *object,
                         int team); // 0x00687980 (reads the object's type byte
                                    // +0x14 for GetTeamMapForType; ret 8)
    void AddPooledObject(const ECBase::ECString &templateName,
                         unsigned int id);                 // 0x00687360 (the creature pools' key, an ECString)
    void AddToMobileObjectList(unsigned int objectId);     // 0x00682420
    void AddToObjectLists(volatile unsigned int objectId); // 0x00682450
    void AddToStaticObjectList(unsigned int id);           // 0x006823F0
    bool AddWaitingObjects();                              // 0x0067F420
    IKDNode *AllocCreatureTreeNode(int type);              // 0x00685A60
    void ApplyAreaDataGrade(Resources *param_1);                // 0x0067AFD0
    int ApplyEffectsAfterLoad();                           // 0x0067AA80
    void ApplyReverbPreset(float fadeTime);                // 0x0067A080
    static KDCreatureBranch *BuildCreatureTreeNode(CCArea *self, KDCreatureList *a, KDCreatureList *b,
                                                   int flag);     // 0x00685D20
    static int __cdecl BuildSaveTemplate(Gff4::RootedFile *definition_arg); // 0x00686490
    CCArea(CResRef resref, int unused, unsigned id);              // 0x00688CB0
    virtual ~CCArea();                                            // 0x0068A7E0
    virtual CCArea *AsArea()                                          // CGameObject slot 2, 0x0079AF30
    {
        return this;
    }
    virtual SEffectsHolder *AsEffectsHolder();             // CGameObject slot 15
    virtual void GetDebugString(ECBase::ECString *);         // CGameObject slot 24
    virtual EffectList *GetEffectList();         // EffectsHolder slot 2, 0x00689A90
    virtual unsigned int Get();                  // SEffectsHolder slot 8
    virtual void RunEventScript(int);            // SEffectsHolder slot 10
    virtual ObjectTimer *GetObjectTimer();              // SEffectsHolder slot 11
    virtual Messages::ClassInfo *GetClassInfo(); // SmartObject slot 0
    virtual void RegisterClass();                // SmartObject slot 2
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()         // StaticClassInfo 0x0067A5E0
    // 0x0068C1E0: compiler-generated copy constructor CCArea(const CCArea&)
    CCObject *CreateObject(int type, const ResRef *templateRef,
                       const Math::Vector4f *position); // 0x00687830
    CCObject *CreateObjectFromTemplate(int type, const ResRef *templateRef,
                                       const Math::Vector4f *position); // 0x006861F0
    bool CreatePool(const ResRef *name, unsigned int size);                   // 0x00687410
    void CreaturesInTheWay(CCCreature *creature, const Math::Vector4f *pos, bool filter,
                           ECBase::ECDynArray<CCCreature *> *out); // 0x0073F230 (filter passed on to
                                                                   // ObjectsNearCreature as pushed)
    int CreatureContactTest(MovementPath *mover, const float *position, unsigned int id, float x, float y, float radius,
                            int distanceMode, int discMode,
                            unsigned int *outId); // 0x0073D570
    void DeleteListedObjects();                   // 0x0067CBA0
    void DeleteObjectById(unsigned int id);       // 0x0067AE60 (DeleteListedObjects
                                                  // 0x0067CBE2: one id pushed, ecx = this)
    // slot 3 of the SmartObject table at +0xD4 (CCArea::vftable_at_d4);
    // 0x0067F9E0 calls the handler registration with MessageRegistry::Get() in
    // ecx
    virtual void RegisterMessageHandlers();    // 0x0067F9E0
    virtual CCArea *Clone();                   // covariant, see the SmartObject table above
    void DestroyAllMobileObjects();            // 0x0067FB90
    void DestroyContents();                    // 0x00684760
    void DestroyMobileObject(unsigned int id); // 0x0067FB20
    void DestroyOwnedObjects();                // 0x0067F5F0
    bool FanSearch(const Math::Vector4f *start, const Vector3 *direction, float maxDistance, MovementPath *path,
                   Math::Vector4f *result);                           // 0x0073DF70
    EventListener *FindEventListener(unsigned int eventId); // 0x0067C010
    // the index in objectIds (sorted by x) to insert an object at x; 0 to append
    // (AddToObjectLists 0x006824AB: the out pointer and the float pushed, ecx =
    // this)
    int FindObjectIndexByX(unsigned int *outIndex, float x);  // 0x0067CD00
    CCObject *GetCCObjectById(unsigned int objectId);         // 0x0067AE90
    void *FindNearestNamedEntry(ECBase::ECString *name, float *position); // 0x0067CDD0
    int GetAreasOfEffectAffecting(
        const Math::Vector4f &position,
        ECBase::ECDynArray<unsigned int> &outIds); // 0x0073EFE0: outIds is the this of ECDynArray<unsigned
                                                   // int>::VectorContains 0x008663A0 (0x0073F033)
    void GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB,
                              std::vector<void *> *outDoors); // 0x00685100
    int GetFirstObjectId(unsigned int *outId);                // 0x0067CC00
    float GetGridCellSize();                                  // 0x0073DE50
    float GetGridClearance(int unused);                       // 0x0067C950
    float GetGridHeightAt(const Math::Vector4f *position);                    // 0x0073DE20
    float GetGroundHeight(const float *position);             // 0x0073D520
    float GroundHeight(const Math::Vector4f *position, bool *found,
                       void *outPoint);       // 0x00685430 (CCCreature::SnapToGround 0x006A5DE0: three
                                              // arguments, ret 0xC, the height in st0)
    int GetNextObjectId(unsigned int *outId); // 0x0067CC80
    IRoomLayout *GetRoomById(int id);                // 0x0067B430
    IRoomLayout *GetRoomByIndex(int index);   // 0x0067B3F0
    unsigned int GetRoomCount();              // 0x0067B4B0
    int GetRoomIdAt(const Math::Vector4f *point);             // 0x0067B3D0
    void *GetTeam(int teamId, int teamType);  // 0x0066E3D0
    // SEffectsHolder overrides (CCArea::vftable_at_cc 0x00B0DE7C: slot 9
    // 0x006898D0, slot 15 0x0067AB40, slot 16 0x0067C070, slot 17 0x00695360)
    unsigned char GetObjectType(); // 0x006898D0
    int CreateVisualForEffect(CGameEffect *effect);
    int CreateVisual(VisualEffectParams *a0, int a1, int a2, Math::Vector4f * a3, Math::Vector4f * a4);
    virtual void RemoveVfx(int handle, int immediate); // 0x00695360
    TeamMap *GetTeamMapForType(int object_type);       // 0x006863C0
    void HandleEvent(int type, int a2, void *p, int a4,
                     int a5);                 // 0x0067F180 (library name; was EventHandler)
    int ResortObjectByX(CGameObject *object); // 0x0067F660 (ret 4)
    void RegisterEventListener(unsigned int listener,
                               int eventType); // 0x00682930 (ret 8)
    unsigned int PlacePooledVfx(unsigned int owner, const Math::Vector4f *position,
                                const Math::Vector4f *orientation); // 0x00685E50 (ret 0xC)
    void CreatePoolCreatures();                     // 0x00687570
    // 0x006849C0 / 0x00684DD0: the ids returned by value (the hidden result
    // first)
    ECBase::ECDynArray<unsigned int> GetNearestObjects(CCObject *source, int typeMask, int count, ECBase::ECString *tag,
                                                       int type, int filter, int a, int b, int c);
    ECBase::ECDynArray<unsigned int> GetNearestObjectsToLocation(Vector3 *position, int typeMask, int count);
    // fld [msg+4] / fstp [this+0x574]; registered as
    // MemberFunctionMessageHandler<CCArea, OnMinimapScaleChangedMessage, &CCArea::HandleMessage>
    // (vftable 0x00B0DA94, RTTI)
    bool HandleMessage(const OnMinimapScaleChangedMessage &msg); // 0x0067A370
    bool ImportanceFilterMatches(int importance, int areaMinImportance,
                                 int mode); // 0x0067A170
    bool IsChunkedLayout();                 // 0x0067B4D0
    static bool IsCurrentAreaRoomLevel();   // 0x0067B860
    int IsEventTypeEnabled(int eventType);  // 0x006800F0
    int IsLocationSafe(Math::Vector4f *param_1, MovementPath *param_2,
                       bool param_3);          // 0x0073DE70
    bool IsSegmentClear(const Math::Vector4f *from, const Math::Vector4f *to); // 0x0067C530
    bool IsSegmentClearExceptMover(const Math::Vector4f *from, const Math::Vector4f *to, MovementPath *controller,
                                   bool excludeCreatures); // 0x0067CFA0
    bool IsSegmentClearOfCreatures(float x0, float y0, float x1, float y1, MovementPath *mover, int limitToStartRadii,
                                   int testPushAside, unsigned int *outBlockerId,
                                   int testWalkTarget);                                            // 0x0073D780
    unsigned char LineOfSight(const Math::Vector4f *from, const Math::Vector4f *to, Math::Vector4f *out, int ignoreId, int flags); // 0x0067C3F0
    bool LineOfSightRaised(float *from, float *to, int mask, float fromRaise, float toRaise,
                           unsigned int flags);            // 0x0067C610
    int Load();                                            // 0x0068B1B0
    bool LoadLayout(unsigned int *are_gff);                        // 0x0067F290
    bool LoadLevelPhysics(Resources *resource);            // 0x0067D850
    unsigned char LoadPathfindExport(Resources *resource); // 0x0067D6F0
    void LoadStaticPhysicsFile(void *position);            // 0x0067B210
    unsigned int ObjectPassesSearchFilter(CCObject *candidate, unsigned int type_mask, ECBase::ECString *tag, int group,
                                          CCObject *source, int hostility, int living,
                                          int perceived); // 0x0067FEC0
    void ObjectsNearCreature(CGameObject *creature, float radius, bool filter,
                             std::vector<CGameObject *> *out);             // 0x0073F0E0
    void RaiseAreaLoadSpecialEvent(CCPlayer *player, unsigned char saved); // 0x0067F1C0
    bool RaycastAllSegmentWalk(__m128 *a, __m128 *b, __m128 *outA, __m128 *outB,
                               CWalkHitInfo *info); // 0x006851D0
    int ReadAreaEffectList(unsigned int *areStruct,
                           Gff4::BlockRef *saveStructPtr); // 0x0067E0D0
    int ReadAreaFields(unsigned *are_gff);                 // 0x00682A70
    int ReadCreatureList(unsigned int *areStruct,
                         Gff4::BlockRef *saveStructPtr); // 0x00683820
    void ReadFromSave(unsigned int *areStruct,
                      Gff4::BlockRef *save); // 0x006882C0
    int ReadPlaceableList(unsigned int *areStruct,
                          Gff4::BlockRef *saveStructPtr); // 0x00683380
    // the explored map's bytes as an ECDynArray (0x00681F87: ECDynArray<unsigned
    // char>::ECDynArray(unsigned int) 0x00485630 on the hidden result)
    ECBase::ECDynArray<unsigned char> ReadSavedAreaMap(Gff4::BlockRef saved); // 0x00681F50
    int ReadSoundList(unsigned int *areStruct,
                      Gff4::BlockRef *saveStructPtr); // 0x0067DA40
    int ReadStoreList(unsigned int *tree,
                      Gff4::BlockRef *structRef);              // 0x0067AC00
    int ReadTriggerList(unsigned int *areStruct, Gff4::BlockRef *saveStructPtr); // 0x00687AC0
    int ReadWaypointList(unsigned int *areStruct,
                         Gff4::BlockRef *saveStructPtr); // 0x0067DE40
    void RebuildCreatureTree();                          // 0x00686C10
    void RebuildReverbPresetList();                      // 0x006866A0
    void RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA,
                                  unsigned int roomB);        // 0x0068C190
    void RemoveFromMobileObjectList(unsigned int id);         // 0x0067FBF0
    void RemoveFromObjectLists(unsigned int objectId);        // 0x0067FC10
    void RemoveFromStaticObjectList(unsigned int id);         // 0x0067FB70
    void RemoveObjectFromTeam(CGameObject *object, int team); // 0x00687A50
    void ResetCreatureTreePools();                            // 0x0067A260
    // NOTE: 0x00707020 actually operates on a SharedCharacterStage* (reads
    // SharedCharacterStage::previousActiveArea at +0x6E8); kept on CCArea to
    // match DAOAddressLibrary.
    void RestorePreviousActive(); // 0x00707020
    void ResumeAfterCutscene();   // 0x0067CAD0
    IRoomLayout * RoomAt(const Math::Vector4f *point);      // 0x0067B3A0
    // 0x00687EC0: its first argument is a room (it calls slot 21,
    // IRoomLayout::CanSeeRoom, on it; RoomsSeen passes GetRoomById's result)
    bool RoomsConnectedForSight(IRoomLayout *room, unsigned int roomId);
    void RoomsSeen(ECBase::ECDynArray<int> *param_1);       // 0x006886F0
    void RunAreaEventScript(void *event);                   // 0x0067D6D0
    void RunEventScript(CScriptEvent *event, ECBase::ECString *script); // 0x0067BFB0
    void SelectFrameBufferEffects(IRoomLayout *source);            // 0x0067E350
    void SetCurrent(bool current);                          // 0x006880E0
    void SetCurrentFrameEffects(bool active);               // 0x0067B1B0
    void SetEventEnabled(int event, int enable);            // 0x00681750
    void SetFocusObject(IRoomLayout *object);                      // 0x0067F5C0
    unsigned char SetMusicVolumeStateByTag(const ECBase::ECString &tag,
                                           int state); // 0x0067C2E0
    void SetSceneActive(bool active);                  // 0x0067C3B0
    void SetSoundsAndMusicActive(bool active);         // 0x0067C160
    int SpatialQueryNode(IKDNode *node, std::vector<CreatureTreeEntry> *result, RoomMask *roomMask,
                         const Math::Vector4f *center,
                         float radius2); // 0x00685B50
    std::vector<CreatureTreeEntry> *SpatialQuerySphere(RoomMask * unused,
                                                       Math::Sphere *sphere); // 0x00686F70 (reads the radius at
                                                                              // +0x20, passes the center at +0x10)
    void StopVfxByKey(int key);                                               // 0x0067D110
    void SuspendForCutscene(int emit);                                        // 0x0067C980
    void UnloadRooms();                                                       // 0x0067B390
    void UnregisterEventListener(unsigned int listener_id,
                                 int event_id);    // 0x0067FAF0
    void UnregisterFromWorld();                    // 0x0067C130
    int Update(float dt);                          // 0x0068AF30
    void UpdateLayout();                           // 0x0067B200
    int UpdateTimerAndEffects();                   // 0x0067A050
    void UpdateTriggersAtListener(float *position); // 0x00682020
    void VisitCreatures_NoOp();                    // 0x0073D710
    int WalkLine(const Math::Vector4f &start, const Math::Vector4f &end, const float &width, float height,
                 CWalkHitInfo *collision); // 0x00685920
    bool WalkRoomsForSight(IRoomLayout *roomp, IRoomLayout *originRoom,
                           unsigned int targetRoomId); // 0x00686A70
    int WalkSegment(const Math::Vector4f &start, const Math::Vector4f &end, float height,
                    CWalkHitInfo *collision); // 0x00685790
    struct StageEntry
    {
        struct Float3
        {
            float x, y, z;
            Float3()
            {
            }
            Float3(const Float3 &o) : x(o.x), y(o.y), z(o.z)
            {
            }
            Float3 &operator=(const Float3 &o)
            {
                x = o.x;
                y = o.y;
                z = o.z;
                return *this;
            }
            Float3 &operator=(const Vector3 &o)
            {
                x = o.x;
                y = o.y;
                z = o.z;
                return *this;
            }
            operator const Vector3 &() const
            {
                return *reinterpret_cast<const Vector3 *>(this);
            }
            operator Vector3 &()
            {
                return *reinterpret_cast<Vector3 *>(this);
            }
        };
        Float3 position;
        Float3 direction;
        ECBase::ECString tag;
        ECBase::ECString resource;
    };
    // data members at their proven offsets
    Core::ListQueue<unsigned int> reverbStack;                  // +0x12C
    ECBase::ECString comments;                                  // +0x13C
    LocString areaName;                                         // +0x158
    ECBase::ECString tag;                                       // +0x180
    void *idInfo;                                               // +0x19C
    ECBase::ECString layoutName;                                // +0x1A0 (CCArea::LoadLayout 0x0067F290)
    Container12 expansions;                                     // +0x1BC
    ECBase::ECDynArray<unsigned int> triggerAndAreaOfEffectIds; // +0x1C0 (structs.csv):
                                                                // GetAreasOfEffectAffecting 0x0073EFE0 walks
                                                                // +0x1C4..+0x1C8, CCTrigger::SetLocation
                                                                // pushes at 0x0079B710
    // the creature pools by template name: AddPooledObject 0x00687360 calls
    // hash_map<std::wstring,?>::count 0x005066E0, StringMap<?>::Insert 0x005CB460
    // and FindOrDefault 0x00680000 on this+0x1D0 and appends to the 0x10-byte
    // ECDynArray<unsigned int> it finds (FindOrAppend 0x0076B540); 0x48 bytes up
    // to teamMaps keyed by ECString: CreatePool 0x00687475 builds its key with
    // the out-of-line empty-string constructor 0x004C0D90
    typedef StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString> CreaturePoolMap;
    NamedHashMap creaturePools; // +0x1D0, copy constructor 0x0068A5B0
    // the team maps by object type: GetTeamMapForType 0x006863C0 calls
    // Map<int,?>::FindValue 0x005D0AB0 on this+0x218 and inserts a new 0x14-byte
    // TeamMap into its tree (std::map::insert 0x00A5F4B0)
    Map<int, TeamMap *> teamMaps; // +0x218
    unsigned char gridMaskBytes;         // +0x22C
    int unk230;                   // +0x230
    int loadingFromSave;          // +0x234: set during CCArea::Load from save tree, cleared when load finishes
    unsigned short loadScreenId;  // +0x238
    int importanceFilter;         // +0x23C
    ECBase::ECDynArray<CCPlaceable *> waitingPlaceables;      // +0x240
    ECBase::ECDynArray<CCCreature *> waitingCreatures;     // +0x250
    ScriptVariableTable variableTable;                        // +0x260
    unsigned char isCurrent;                                  // +0x334 (SetCurrent 0x006880E0 compares the new
                                                              // value with it and stores it, a byte)
    ECBase::ECDynArray<unsigned int> trapIds;                 // +0x338
    ECBase::ECDynArray<unsigned int> reverbTriggerIds;        // +0x348
    ECBase::ECDynArray<unsigned int> volumeTriggerIds;        // +0x358
    ECBase::ECDynArray<unsigned int> soundsRegionsAtListener; // +0x368
    ECBase::ECDynArray<unsigned int> *reverbTriggersNow;      // +0x378
    ECBase::ECDynArray<unsigned int> *reverbTriggersBefore;   // +0x37C
    int unk380;                                               // +0x380
    int unk384;                                               // +0x384
    int unk388;                                               // +0x388
    ECBase::ECString eventScriptName;                         // +0x38C (ScriptCommand::HANDLEEVENT_STRING 0x006589F5:
                                                              // ECString::operator= 0x004C2AB0 from it)
    std::set<int> disabledEvents;                             // +0x3A8
    ECBase::ECDynArray<EventListener *> eventListeners;  // +0x3B4
    CScriptEvent *currentEvent;                               // +0x3C4
    CScriptEvent *redirectedEvent;                            // +0x3C8
    int unk3CC;                                               // +0x3CC
    int unk3D0;
    int unk3D4;
    int unk3D8;
    float unk3DC;
    float unk3E0;
    float unk3E4;
    int unk3E8;
    int unk3EC;
    int unk3F0;
    int unk3F4;
    int unk3F8;
    unsigned char updateActive;                         // +0x3FC
    ObjectTimer *objectTimer;                           // +0x400
    ECBase::ECDynArray<unsigned int> soundObjectIds;    // +0x404
    ECBase::ECDynArray<ECBase::ECString> reverbPresets; // +0x414
    ECBase::ECString reverbPreset;                      // +0x424 (0x0067A080 passes it to
                                                        // SoundManager::SetReverbPreset(const
                                                        // ECString&) 0x005B7790)
    ECBase::ECString musicPreset;                       // +0x440 (SetSoundsAndMusicActive 0x0067C160 passes it to
                                                        // MusicController::SetTheme(ECString&) 0x005BB510)
    unsigned char sceneActive;                          // +0x45C
    // +0x460: unsigned ids: CCArea::RoomsSeen 0x006888D0 passes it the address of
    // an element of its found list, whose out-of-range element is
    // ECDynArray<unsigned int>::s_default (0x00C313C0)
    ECBase::ECDynArray<unsigned int> roomsViewed;
    ECBase::ECDynArray<unsigned int> visitedRoomIds;         // +0x470
    SmartData::Attribute<ECBase::ECString> resRefAttribute;  // +0x480
    SmartData::Attribute<ECBase::ECString> nameAttribute;    // +0x4A8
    SmartData::Attribute<ECBase::ECString> minimapAttribute; // +0x4D0
    ExploredAreaMap *exploredMap;                            // +0x4F8
    SmartData::Attribute<int> northAttribute;                // +0x4FC
    SmartData::Attribute<float> minimapBottom;               // +0x50C
    SmartData::Attribute<float> minimapLeft;                 // +0x51C
    SmartData::Attribute<float> minimapTop;                  // +0x52C
    SmartData::Attribute<float> minimapRight;                // +0x53C
    SmartData::Attribute<float> minimapWidth;                // +0x54C
    SmartData::Attribute<float> minimapHeight;               // +0x55C
    // the minimap texture: SetCurrent 0x006880E0 assigns TextureManager::Load's
    // result (SynchSafePointer<?>::operator= 0x004F4710) on this+0x56C, and
    // clears it (operator=(T*) 0x00458420 with 0) when the area stops being
    // current
    Multithreading::SynchSafePointer<Graphics::Texture> minimapTexture; // +0x56C
    float minimapScale;                                                 // +0x574 (0x0067A370 stores it with fstp)
    float mapPixelsX;                                                   // +0x578
    float mapPixelsY;                                                   // +0x57C
    Resources resources;                                                // +0x580
    IKDNode *creatureTree;                                                 // +0x584
    ECBase::ECDynArray<IKDNode *> treeLeavesByY;       // +0x588 (one element type with nodePools: default 0x00C34D34)
    ECBase::ECDynArray<IKDNode *> treeLeavesByX;       // +0x598
    ECBase::ECDynArray<CreatureTreeEntry> queryResult; // +0x5A8
    // the creature tree's node pools by node type, [0] leaves and [1] branches:
    // AllocCreatureTreeNode 0x00685A60 indexes this+0x5B8 by type * 0x10
    // (treeNodesUsed by type * 4), one s_default (0x00C34D34) for both element
    // types
    ECBase::ECDynArray<IKDNode *> nodePools[2];     // +0x5B8
    unsigned int treeNodesUsed[2];                  // +0x5D8
    int queryBranchesVisited;                       // +0x5E0
    int queryLeavesTested;                          // +0x5E4
    int creatureTreeCount;                                     // +0x5E8
    int queryLeavesRejected;                        // +0x5EC
    int queryBranchesCulled;                        // +0x5F0
    Renderer::FrameBufferEffects *frameEffects;     // +0x5F4
    ECBase::ECDynArray<CGameObject *> ownedObjects; // +0x5F8
    unsigned char roomsSeenDirty;                   // +0x608
    ECBase::ECDynArray<int> lastPartyRooms;         // +0x60C
    ECBase::ECDynArray<int> partyRooms;             // +0x61C
    Graphics::ISceneInstance *scene;                // +0x62C
    CPhysicsTriggerReport *physicsTriggerReport;    // +0x630
    // the doors between two rooms, keyed by the (lower, higher) room id pair:
    // GetDoorsBetweenRooms 0x00685100 calls Map::TryFind 0x0067FC80 on this+0x634
    // and reads the found node's value at +0x14 (an 8-byte, 4-aligned key) as an
    // id array (ECDynArray<unsigned int>::s_default for an index past its end);
    // 0x24 bytes up to chunkManager_658
    typedef RoomDoorMap DoorMap;
    RoomDoorMap doorsBetweenRooms;                    // +0x634, copy constructor 0x0068C120
    EC::ChunkManager *chunkManager_658;               // +0x658
    EffectList *effectList;                           // +0x65C
    unsigned int flags;                               // +0x660
    unsigned int gridWidth;                              // +0x664
    unsigned int gridHeight;                              // +0x668
    unsigned int noRest;                              // +0x66C
    ECBase::ECDynArray<unsigned int> staticObjectIds; // +0x670
    ECBase::ECDynArray<unsigned int> creatures;       // +0x680
    ECBase::ECDynArray<unsigned int> objectIds;       // +0x690
    ECBase::ECDynArray<StageEntry> stages;            // +0x6A0
    int objectCursor;                                 // +0x6B0 (GetFirstObjectId 0x0067CC00: mov dword
                                                      // [esi+0x6b0],0; GetNextObjectId 0x0067CC80 increments it
                                                      // and compares it signed with objectIds' size)
    int areaId;                                       // +0x6B4 (0x0067AFD0: the id it looks up in CRules table 0xE1)
    ECBase::ECString colorCurveName;                  // +0x6B8 (0x0067AFD0 assigns it with
                                                      // ECString::operator= 0x004C2AB0)
    unsigned char unk6D4;                             // +0x6D4
    ECBase::ECDynArray<PooledVfx> pooledVfx;          // +0x6D8
                                                      // static_assert(sizeof(CCArea) == 0x6E8);  // structs.csv
};

typedef char CCArea_reverbStack_at_0x12C[offsetof(CCArea, reverbStack) == 0x12C ? 1 : -1];
typedef char CCArea_tag_at_0x180[offsetof(CCArea, tag) == 0x180 ? 1 : -1];
typedef char CCArea_creaturePools_at_0x1D0[offsetof(CCArea, creaturePools) == 0x1D0 ? 1 : -1];
typedef char CCArea_teamMaps_at_0x218[offsetof(CCArea, teamMaps) == 0x218 ? 1 : -1];
typedef char CCArea_loadingFromSave_at_0x234[offsetof(CCArea, loadingFromSave) == 0x234 ? 1 : -1];
typedef char CCArea_waitingPlaceables_at_0x240[offsetof(CCArea, waitingPlaceables) == 0x240 ? 1 : -1];
typedef char CCArea_waitingCreatures_at_0x250[offsetof(CCArea, waitingCreatures) == 0x250 ? 1 : -1];
typedef char CCArea_isCurrent_at_0x334[offsetof(CCArea, isCurrent) == 0x334 ? 1 : -1];
typedef char CCArea_reverbTriggerIds_at_0x348[offsetof(CCArea, reverbTriggerIds) == 0x348 ? 1 : -1];
typedef char CCArea_volumeTriggerIds_at_0x358[offsetof(CCArea, volumeTriggerIds) == 0x358 ? 1 : -1];
typedef char CCArea_soundsRegionsAtListener_at_0x368[offsetof(CCArea, soundsRegionsAtListener) == 0x368 ? 1 : -1];
typedef char CCArea_reverbTriggersNow_at_0x378[offsetof(CCArea, reverbTriggersNow) == 0x378 ? 1 : -1];
typedef char CCArea_reverbTriggersBefore_at_0x37C[offsetof(CCArea, reverbTriggersBefore) == 0x37C ? 1 : -1];
typedef char CCArea_eventScriptName_at_0x38C[offsetof(CCArea, eventScriptName) == 0x38C ? 1 : -1];
typedef char CCArea_eventListeners_at_0x3B4[offsetof(CCArea, eventListeners) == 0x3B4 ? 1 : -1];
typedef char CCArea_currentEvent_at_0x3C4[offsetof(CCArea, currentEvent) == 0x3C4 ? 1 : -1];
typedef char CCArea_redirectedEvent_at_0x3C8[offsetof(CCArea, redirectedEvent) == 0x3C8 ? 1 : -1];
typedef char CCArea_objectTimer_at_0x400[offsetof(CCArea, objectTimer) == 0x400 ? 1 : -1];
typedef char CCArea_soundObjectIds_at_0x404[offsetof(CCArea, soundObjectIds) == 0x404 ? 1 : -1];
typedef char CCArea_reverbPresets_at_0x414[offsetof(CCArea, reverbPresets) == 0x414 ? 1 : -1];
typedef char CCArea_reverbPreset_at_0x424[offsetof(CCArea, reverbPreset) == 0x424 ? 1 : -1];
typedef char CCArea_musicPreset_at_0x440[offsetof(CCArea, musicPreset) == 0x440 ? 1 : -1];
typedef char CCArea_sceneActive_at_0x45C[offsetof(CCArea, sceneActive) == 0x45C ? 1 : -1];
typedef char CCArea_roomsViewed_at_0x460[offsetof(CCArea, roomsViewed) == 0x460 ? 1 : -1];
typedef char CCArea_visitedRoomIds_at_0x470[offsetof(CCArea, visitedRoomIds) == 0x470 ? 1 : -1];
typedef char CCArea_resRefAttribute_at_0x480[offsetof(CCArea, resRefAttribute) == 0x480 ? 1 : -1];
typedef char CCArea_nameAttribute_at_0x4A8[offsetof(CCArea, nameAttribute) == 0x4A8 ? 1 : -1];
typedef char CCArea_minimapAttribute_at_0x4D0[offsetof(CCArea, minimapAttribute) == 0x4D0 ? 1 : -1];
typedef char CCArea_exploredMap_at_0x4F8[offsetof(CCArea, exploredMap) == 0x4F8 ? 1 : -1];
typedef char CCArea_northAttribute_at_0x4FC[offsetof(CCArea, northAttribute) == 0x4FC ? 1 : -1];
typedef char CCArea_minimapBottom_at_0x50C[offsetof(CCArea, minimapBottom) == 0x50C ? 1 : -1];
typedef char CCArea_minimapLeft_at_0x51C[offsetof(CCArea, minimapLeft) == 0x51C ? 1 : -1];
typedef char CCArea_minimapTop_at_0x52C[offsetof(CCArea, minimapTop) == 0x52C ? 1 : -1];
typedef char CCArea_minimapRight_at_0x53C[offsetof(CCArea, minimapRight) == 0x53C ? 1 : -1];
typedef char CCArea_minimapWidth_at_0x54C[offsetof(CCArea, minimapWidth) == 0x54C ? 1 : -1];
typedef char CCArea_minimapHeight_at_0x55C[offsetof(CCArea, minimapHeight) == 0x55C ? 1 : -1];
typedef char CCArea_minimapTexture_at_0x56C[offsetof(CCArea, minimapTexture) == 0x56C ? 1 : -1];
typedef char CCArea_minimapScale_at_0x574[offsetof(CCArea, minimapScale) == 0x574 ? 1 : -1];
typedef char CCArea_mapPixelsX_at_0x578[offsetof(CCArea, mapPixelsX) == 0x578 ? 1 : -1];
typedef char CCArea_mapPixelsY_at_0x57C[offsetof(CCArea, mapPixelsY) == 0x57C ? 1 : -1];
typedef char CCArea_creatureTree_at_0x584[offsetof(CCArea, creatureTree) == 0x584 ? 1 : -1];
typedef char CCArea_treeLeavesByY_at_0x588[offsetof(CCArea, treeLeavesByY) == 0x588 ? 1 : -1];
typedef char CCArea_treeLeavesByX_at_0x598[offsetof(CCArea, treeLeavesByX) == 0x598 ? 1 : -1];
typedef char CCArea_queryResult_at_0x5A8[offsetof(CCArea, queryResult) == 0x5A8 ? 1 : -1];
typedef char CCArea_nodePools_at_0x5B8[offsetof(CCArea, nodePools) == 0x5B8 ? 1 : -1];
typedef char CCArea_treeNodesUsed_at_0x5D8[offsetof(CCArea, treeNodesUsed) == 0x5D8 ? 1 : -1];
typedef char CCArea_frameEffects_at_0x5F4[offsetof(CCArea, frameEffects) == 0x5F4 ? 1 : -1];
typedef char CCArea_ownedObjects_at_0x5F8[offsetof(CCArea, ownedObjects) == 0x5F8 ? 1 : -1];
typedef char CCArea_roomsSeenDirty_at_0x608[offsetof(CCArea, roomsSeenDirty) == 0x608 ? 1 : -1];
typedef char CCArea_lastPartyRooms_at_0x60C[offsetof(CCArea, lastPartyRooms) == 0x60C ? 1 : -1];
typedef char CCArea_partyRooms_at_0x61C[offsetof(CCArea, partyRooms) == 0x61C ? 1 : -1];
typedef char CCArea_scene_at_0x62C[offsetof(CCArea, scene) == 0x62C ? 1 : -1];
typedef char CCArea_physicsTriggerReport_at_0x630[offsetof(CCArea, physicsTriggerReport) == 0x630 ? 1 : -1];
typedef char CCArea_doorsBetweenRooms_at_0x634[offsetof(CCArea, doorsBetweenRooms) == 0x634 ? 1 : -1];
typedef char CCArea_chunkManager_658_at_0x658[offsetof(CCArea, chunkManager_658) == 0x658 ? 1 : -1];
typedef char CCArea_effectList_at_0x65C[offsetof(CCArea, effectList) == 0x65C ? 1 : -1];
typedef char CCArea_staticObjectIds_at_0x670[offsetof(CCArea, staticObjectIds) == 0x670 ? 1 : -1];
typedef char CCArea_creatures_at_0x680[offsetof(CCArea, creatures) == 0x680 ? 1 : -1];
typedef char CCArea_objectIds_at_0x690[offsetof(CCArea, objectIds) == 0x690 ? 1 : -1];
typedef char CCArea_colorCurveName_at_0x6B8[offsetof(CCArea, colorCurveName) == 0x6B8 ? 1 : -1];
typedef char CCArea_pooledVfx_at_0x6D8[offsetof(CCArea, pooledVfx) == 0x6D8 ? 1 : -1];
typedef char CCArea_size_0x6E8[sizeof(CCArea) == 0x6E8 ? 1 : -1];
