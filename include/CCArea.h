#pragma once
#include "Math/Vector4f.h"
// CCArea: a loaded area (level). The one definition of the class.
//
// From the exe: RTTI bases and offsets CGameObject +0x0, CResARE +0x18, SEffectsHolder +0xCC, SmartData::SmartObject
// +0xD4 (the constructor 0x00688CB0 and copy constructor 0x0068C1E0 set the seven vftables: CCArea::vftable 0x00B0DE04
// and _at_18/_at_cc/_at_d4/_at_dc/_at_f0/_at_f4); sizeof 0x6E8 (data/structs.csv). The bases' sizes from their headers
// put the first member of CCArea's own at +0x12C, as the exe has it.
//
// Virtual functions: the overrides the exe's tables show.
// - Primary table (CGameObject's 29 slots, no new ones): slot 0 destructor, 15 AsEffectsHolder, 24 GetDebugString.
//   Slot 2 (0x0079AF30, folded "return this") overrides CGameObject's vf08 and is not declared: EffectsHolder's slot 2
//   is also named vf08 with another return type, so one declaration here would override both.
// - SEffectsHolder table (+0xCC): Get 8, GetObjectType 9, RunEventScript 10, GetObjectTimer 11, CreateVisualForEffect 15,
//   CreateVisual 16, RemoveVfx 17 (and slot 2, 0x00689A90 returning effectList: EffectsHolder::vf08, see above).
// - SmartObject table (+0xD4): GetClassInfo 0, Clone 1, RegisterClass 2, RegisterMessageHandlers 3, destructor 4, and
//   slot 5, CCArea::CloneArea 0x0068CA40. SmartData/SmartObject.h does not declare a sixth slot of its own table yet,
//   so CloneArea is not declared here (declared, it would become a new slot 29 of the primary table instead).
//
// Data members: the ones matched code proves and uses, at their offsets; the bytes between stay padding until a
// function proves them (dev: tools/classview.py CCArea lists every member seen so far).

#include <stddef.h>
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "CResARE.h"
#include "SEffectsHolder.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "Math/CollisionOutputParameter.h"
#include "ECBase/ECString.h"

class IKDNode;
class CCObject;
class MovementPath;
class OnMinimapScaleChangedMessage;
class CScriptEvent;
class CreatureTreeEntry;
class EventListenerEntry;
class HitInfo;
class KDCreatureList;
class KDCreatureNode;
class PooledVfx;
class QuerySphere;
class Resources;
class Room;
class Visitor;
class KDCreatureBranch;
class ECStackInt;
template<class T> class ECStack;
class ExploredAreaMap;
class ObjectTimer;
class CPhysicsTriggerReport;
class EffectList;
namespace Renderer { class FrameBufferEffects; }
namespace Graphics { class ISceneInstance; }
namespace EC { class ChunkManager; }
#include "Map.h"
#include <vector>
// The team map of an object type: Map<int,?> (GetTeam 0x0066E3D0 passes GetTeamMapForType's result to Map<int,?>::FindValue\n// 0x005D0AB0); each value is a team's vector of objects (Core::MapEraseDeleteVector<int,?> 0x00680DE0 deletes it).
typedef Map<int, std::vector<void*>*> TeamMap;
class OnMinimapScaleChangedMessage;
#include "ResRef.h"
class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject {
    // bases at offsets: CGameObject +0x0, CResARE +0x18, SEffectsHolder +0xCC, SmartData::SmartObject +0xD4
public:

    void RemoveFromCreatureTree(void* creature);                          // 0x0067D0F0
    void RestoreStateOnObjects();                                         // 0x0067C0D0
    void GetReverbPresetAtPoint(float* point, ECBase::ECString* outName);  // reverb preset name at a point (0x006AA4D0 calls it)
    // CCCreature::SnapToGround 0x006B1790: a free spot near pos along dir / a safe location around position
    int NearestFree(const Math::Vector4f* pos, const Math::Vector4f* dir, float radius, MovementPath* path, int reachable, Math::Vector4f* out);
    int GetSafeLocation(const Math::Vector4f* position, float maxRadius, MovementPath* path, int reachable, Math::Vector4f* out, bool snap, int creatureCheck, float minRadius);
    void RemoveObject(unsigned int objectId);                             // 0x0068B050


    void ActivateSavingPrevious();  // 0x00707040
    unsigned char ActivateSoundByTag(const ECBase::ECString& tag, bool active);  // 0x0067C230
    int AddObject(unsigned int id, int flag);  // 0x0068BF90
    void AddPooledObject(const std::wstring& templateName, unsigned int id);  // 0x00687360
    void AddToMobileObjectList(unsigned int objectId);  // 0x00682420
    void AddToObjectLists(volatile unsigned int objectId);  // 0x00682450
    void AddToStaticObjectList(unsigned int id);  // 0x006823F0
    bool AddWaitingObjects();  // 0x0067F420
    IKDNode* AllocCreatureTreeNode(int type);  // 0x00685A60
    void ApplyAreaDataGrade(void* param_1);  // 0x0067AFD0
    int ApplyEffectsAfterLoad();  // 0x0067AA80
    void ApplyReverbPreset(float fadeTime);  // 0x0067A080
    static KDCreatureBranch* BuildCreatureTreeNode(CCArea* self, KDCreatureList* a, KDCreatureList* b, int flag);  // 0x00685D20
    static void* __cdecl BuildSaveTemplate(void* definition_arg);  // 0x00686490
    CCArea(ResRef resref,int unused,unsigned id);  // 0x00688CB0
    CCArea* CopyArea(const CCArea& source);  // 0x0068C1E0
    void* CreateObject(int type, ResRef* templateRef, const Math::Vector4f* position);  // 0x00687830
    CCObject* CreateObjectFromTemplate(int type, ResRef* templateRef, const Math::Vector4f* position);  // 0x006861F0
    bool CreatePool(ResRef* name, unsigned int size);  // 0x00687410
    static int __stdcall CreatureContactTest(MovementPath* mover, const float* position, unsigned int id, float x, float y, float radius, int distanceMode, int discMode, unsigned int* outId);  // 0x0073D570
    void DeleteListedObjects();  // 0x0067CBA0
    void DestroyAllMobileObjects();  // 0x0067FB90
    void DestroyMobileObject(unsigned int id);  // 0x0067FB20
    void DestroyOwnedObjects();  // 0x0067F5F0
    bool FanSearch(const Math::Vector4f* start, const Vector3* direction, float maxDistance, MovementPath* path, Math::Vector4f* result);  // 0x0073DF70
    EventListenerEntry* FindEventListenerEntry(unsigned int eventId);  // 0x0067C010
    void* FindNearestNamedEntry(void* name, float* position);  // 0x0067CDD0
    int GetAreasOfEffectAffecting(const Math::Vector4f& position, std::vector<unsigned int>& outIds);  // 0x0073EFE0
    void GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void*>* outDoors);  // 0x00685100
    int GetFirstObjectId(unsigned int* outId);  // 0x0067CC00
    float GetGridCellSize();  // 0x0073DE50
    float GetGridClearance(int unused);  // 0x0067C950
    float GetGridHeightAt(void* position);  // 0x0073DE20
    float GetGroundHeight(const float* position);  // 0x0073D520
    int GetNextObjectId(unsigned int* outId);  // 0x0067CC80
    void* GetRoomById(int id);  // 0x0067B430
    void* GetRoomByIndex(int index);  // 0x0067B3F0
    unsigned int GetRoomCount();  // 0x0067B4B0
    int GetRoomIdAt(void* point);  // 0x0067B3D0
    void* GetTeam(int teamId, int teamType);  // 0x0066E3D0
    // SEffectsHolder overrides (CCArea::vftable_at_cc 0x00B0DE7C: slot 15 0x0067AB40, slot 16 0x0067C070)
    int CreateVisualForEffect(void* effect);
    int CreateVisual(int a0, int a1, int a2, int a3, int a4);
    TeamMap* GetTeamMapForType(int object_type);  // 0x006863C0
    void HandleEvent(int type, int a2, void** p, int a4, int a5);  // 0x0067F180 (library name; was EventHandler)
    int ResortObjectByX(void* object);  // 0x0067F660 (ret 4)
    void RegisterEventListener(unsigned int listener, int eventType);  // 0x00682930 (ret 8)
    float GroundHeight(void* pos, void* found, void* outPoint);  // 0x00685430 (ret 0xC, result on the x87 stack)
    unsigned int PlacePooledVfx(unsigned int owner, void* position, void* orientation);  // 0x00685E50 (ret 0xC)
    void CreatePoolCreatures();  // 0x00687570
    void AddObjectToTeam(void* object, int team);  // 0x00687980 (ret 8)
    // 0x006849C0 / 0x00684DD0: the ids returned by value (the hidden result first)
    ECBase::ECDynArray<unsigned int> GetNearestObjects(CCObject* source, int typeMask, int count, ECBase::ECString* tag, int type, int filter, int a, int b, int c);
    ECBase::ECDynArray<unsigned int> GetNearestObjectsToLocation(Vector3* position, int typeMask, int count);
    // 0x0067A370: fld [msg+4] / fstp [this+0x574]. The message class: the library's handler
    // MemberFunctionMessageHandler<CCArea,OnMinimapScaleChangedMessage,...> (vftable 0x00B0DA94).
    bool HandleMessage_OnMinimapScaleChangedMessage(const OnMinimapScaleChangedMessage* msg);
    static bool __stdcall ImportanceFilterMatches(int importance, int areaMinImportance, int mode);  // 0x0067A170
    bool IsChunkedLayout();  // 0x0067B4D0
    static bool IsCurrentAreaRoomLevel();  // 0x0067B860
    bool IsEventTypeEnabled(int eventType);  // 0x006800F0
    int IsLocationSafe(Math::Vector4f* param_1, MovementPath* param_2, bool param_3);  // 0x0073DE70
    bool IsSegmentClear(void* from, void* to);  // 0x0067C530
    bool IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures);  // 0x0067CFA0
    unsigned char LineOfSight(void* from, void* to, Math::Vector4f* out, int ignoreId, int flags);  // 0x0067C3F0
    bool LineOfSightRaised(float* from, float* to, int mask, float fromRaise, float toRaise, unsigned int flags);  // 0x0067C610
    unsigned char LoadPathfindExport(Resources* resource);  // 0x0067D6F0
    void LoadStaticPhysicsFile(void* position);  // 0x0067B210
    static unsigned int __stdcall ObjectPassesSearchFilter(CCObject* candidate, unsigned int type_mask, ECBase::ECString* tag, int group, CCObject* source, int hostility, int living, int perceived);  // 0x0067FEC0
    void ObjectsNearCreature(CGameObject* creature, float radius, bool filter, std::vector<CGameObject*>* out);  // 0x0073F0E0
    void RaiseAreaLoadSpecialEvent(void* player, bool saved);  // 0x0067F1C0
    bool RaycastAllSegmentWalk(__m128* a, __m128* b, __m128* outA, __m128* outB, HitInfo* info);  // 0x006851D0
    int ReadAreaEffectList(void* areStruct, Gff4::BlockRef* saveStructPtr);  // 0x0067E0D0
    int ReadAreaFields(unsigned* are_gff);  // 0x00682A70
    void ReadFromSave(unsigned int* areStruct, Gff4::BlockRef* save);  // 0x006882C0
    static std::vector<unsigned char> __stdcall ReadSavedAreaMap(Gff4::BlockRef saved);  // 0x00681F50
    int ReadSoundList(unsigned int* areStruct, Gff4::BlockRef* saveStructPtr);  // 0x0067DA40
    int ReadStoreList(unsigned int* tree, Gff4::BlockRef* structRef);  // 0x0067AC00
    void RebuildCreatureTree();  // 0x00686C10
    void RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA, unsigned int roomB);  // 0x0068C190
    void RegisterHandler_OnMinimapScaleChangedMessage();  // 0x0067D3B0
    void RemoveFromMobileObjectList(unsigned int id);  // 0x0067FBF0
    void RemoveFromObjectLists(unsigned int objectId);  // 0x0067FC10
    void RemoveFromStaticObjectList(unsigned int id);  // 0x0067FB70
    void RemoveObjectFromTeam(CGameObject* object, int team);  // 0x00687A50
    void ResetCreatureTreePools();  // 0x0067A260
    void RestorePreviousActive();  // 0x00707020
    void ResumeAfterCutscene();  // 0x0067CAD0
    int RoomAt(void* point);  // 0x0067B3A0
    bool RoomsConnectedForSight(Visitor* visitor, unsigned int roomId);  // 0x00687EC0
    void RoomsSeen(ECBase::ECDynArray<int>* param_1);  // 0x006886F0
    void RunAreaEventScript(void* event);  // 0x0067D6D0
    void RunEventScript(CScriptEvent* event, void* script);  // 0x0067BFB0
    void SelectFrameBufferEffects(void* source);  // 0x0067E350
    void SetCurrent(bool current);  // 0x006880E0
    void SetCurrentFrameEffects(bool active);  // 0x0067B1B0
    void SetFocusObject(void* object);  // 0x0067F5C0
    unsigned char SetMusicVolumeStateByTag(const ECBase::ECString& tag, int state);  // 0x0067C2E0
    void SetSceneActive(bool active);  // 0x0067C3B0
    void SetSoundsAndMusicActive(bool active);  // 0x0067C160
    std::vector<CreatureTreeEntry>* SpatialQuerySphere(int unused, QuerySphere* sphere);  // 0x00686F70
    void StopVfxByKey(int key);  // 0x0067D110
    void SuspendForCutscene(int emit);  // 0x0067C980
    void UnloadRooms();  // 0x0067B390
    void UnregisterEventListener(unsigned int listener_id, int event_id);  // 0x0067FAF0
    void UnregisterFromWorld();  // 0x0067C130
    int Update(int unused);  // 0x0068AF30
    void UpdateLayout();  // 0x0067B200
    int UpdateTimerAndEffects();  // 0x0067A050
    void UpdateTriggersAtListener(void* position);  // 0x00682020
    static void VisitCreatures_NoOp();  // 0x0073D710
    int WalkLine(const Vector3& start, const Vector3& end, const float& width, float height, Math::CollisionOutputParameter* collision);  // 0x00685920
    bool WalkRoomsForSight(Room* roomp, Room* originRoom, unsigned int targetRoomId);  // 0x00686A70
    int WalkSegment(const Vector3& start, const Vector3& end, float height, Math::CollisionOutputParameter* collision);  // 0x00685790
    // data members at their proven offsets; size of base CGameObject unknown: members below its end may be listed
    unsigned char reverbStack[0xC];  // +0x12C (an ECStack<int>, type not declared yet)
    unsigned char unk138[0x48];
    ECBase::ECString tag;  // +0x180
    unsigned char unk19C[0x98];
    int loadedFromSave;  // +0x234
    unsigned char unk238[0x8];
    ECBase::ECDynArray<unsigned int> waitingPlaceables;  // +0x240
    ECBase::ECDynArray<unsigned int> waitingCreatures;  // +0x250
    unsigned char unk260[0xD8];
    unsigned char unk338[0x10];
    ECBase::ECDynArray<unsigned int> reverbTriggerIds;  // +0x348
    ECBase::ECDynArray<unsigned int> volumeTriggerIds;  // +0x358
    char unk368[16];  // +0x368
    std::vector<unsigned int>* reverbTriggersNow;  // +0x378
    std::vector<unsigned int>* reverbTriggersBefore;  // +0x37C
    unsigned char unk380[0xC];
    std::wstring eventScriptName;  // +0x38C
    unsigned char unk3A8[0xC];
    std::vector<EventListenerEntry*> eventListeners;  // +0x3B4
    CScriptEvent* currentEvent;  // +0x3C4
    CScriptEvent* redirectedEvent;  // +0x3C8
    unsigned char unk3CC[0x34];
    ObjectTimer* objectTimer;  // +0x400
    ECBase::ECDynArray<unsigned int> soundObjectIds;  // +0x404
    ECBase::ECDynArray<std::wstring> reverbPresets;  // +0x414
    ECBase::ECString reverbPreset;  // +0x424 (0x0067A080 passes it to SoundManager::SetReverbPreset(const ECString&) 0x005B7790)
    std::wstring musicPreset;  // +0x440
    unsigned char sceneActive;  // +0x45C
    unsigned char unk45D[0x3];
    ECBase::ECDynArray<int> roomsViewed;  // +0x460
    ECBase::ECDynArray<int> visitedRoomIds;  // +0x470
    SmartData::Attribute<ECBase::ECString> resRefAttribute;  // +0x480
    SmartData::Attribute<ECBase::ECString> nameAttribute;  // +0x4A8
    SmartData::Attribute<ECBase::ECString> minimapAttribute;  // +0x4D0
    ExploredAreaMap* exploredMap;  // +0x4F8
    SmartData::Attribute<int> northAttribute;  // +0x4FC
    SmartData::Attribute<float> minimapBottom;  // +0x50C
    SmartData::Attribute<float> minimapLeft;  // +0x51C
    SmartData::Attribute<float> minimapTop;  // +0x52C
    SmartData::Attribute<float> minimapRight;  // +0x53C
    SmartData::Attribute<float> minimapWidth;  // +0x54C
    SmartData::Attribute<float> minimapHeight;  // +0x55C
    unsigned char unk56C[0x8];
    float minimapScale;  // +0x574 (0x0067A370 stores it with fstp)
    float mapPixelsX;  // +0x578
    float mapPixelsY;  // +0x57C
    int unk580;
    void* creatureTree;  // +0x584
    ECBase::ECDynArray<KDCreatureNode*> treeLeavesByY;  // +0x588
    ECBase::ECDynArray<KDCreatureNode*> treeLeavesByX;  // +0x598
    ECBase::ECDynArray<CreatureTreeEntry> queryResult;  // +0x5A8
    std::vector<void*> leafPool;  // +0x5B8
    std::vector<void*> branchPool;  // +0x5C8
    unsigned int treeNodesUsed[2];  // +0x5D8
    unsigned char unk5E0[0x14];
    Renderer::FrameBufferEffects* frameEffects;  // +0x5F4
    ECBase::ECDynArray<void*> ownedObjects;  // +0x5F8
    unsigned char unk608;  // +0x608
    unsigned char unk609[0x3];
    ECBase::ECDynArray<int> lastPartyRooms;  // +0x60C
    ECBase::ECDynArray<int> partyRooms;  // +0x61C
    Graphics::ISceneInstance* scene;  // +0x62C
    CPhysicsTriggerReport* physicsTriggerReport;  // +0x630
    unsigned char unk634[0x24];
    EC::ChunkManager* chunkManager_658;  // +0x658
    EffectList* effectList;  // +0x65C
    unsigned char unk660[0x10];
    ECBase::ECDynArray<unsigned int> staticObjectIds;  // +0x670
    ECBase::ECDynArray<unsigned int> creatures;  // +0x680
    ECBase::ECDynArray<unsigned int> objectIds;  // +0x690
    unsigned char unk6A0[0x14];
    int areaId;  // +0x6B4 (0x0067AFD0: the id it looks up in CRules table 0xE1)
    ECBase::ECString colorCurveName;  // +0x6B8 (0x0067AFD0 assigns it with ECString::operator= 0x004C2AB0)
    int unk6D4;
    ECBase::ECDynArray<PooledVfx> pooledVfx;  // +0x6D8
    // static_assert(sizeof(CCArea) == 0x6E8);  // structs.csv
};

typedef char CCArea_reverbStack_at_0x12C[offsetof(CCArea, reverbStack) == 0x12C ? 1 : -1];
typedef char CCArea_tag_at_0x180[offsetof(CCArea, tag) == 0x180 ? 1 : -1];
typedef char CCArea_loadedFromSave_at_0x234[offsetof(CCArea, loadedFromSave) == 0x234 ? 1 : -1];
typedef char CCArea_waitingPlaceables_at_0x240[offsetof(CCArea, waitingPlaceables) == 0x240 ? 1 : -1];
typedef char CCArea_waitingCreatures_at_0x250[offsetof(CCArea, waitingCreatures) == 0x250 ? 1 : -1];
typedef char CCArea_reverbTriggerIds_at_0x348[offsetof(CCArea, reverbTriggerIds) == 0x348 ? 1 : -1];
typedef char CCArea_volumeTriggerIds_at_0x358[offsetof(CCArea, volumeTriggerIds) == 0x358 ? 1 : -1];
typedef char CCArea_unk368_at_0x368[offsetof(CCArea, unk368) == 0x368 ? 1 : -1];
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
typedef char CCArea_minimapScale_at_0x574[offsetof(CCArea, minimapScale) == 0x574 ? 1 : -1];
typedef char CCArea_mapPixelsX_at_0x578[offsetof(CCArea, mapPixelsX) == 0x578 ? 1 : -1];
typedef char CCArea_mapPixelsY_at_0x57C[offsetof(CCArea, mapPixelsY) == 0x57C ? 1 : -1];
typedef char CCArea_creatureTree_at_0x584[offsetof(CCArea, creatureTree) == 0x584 ? 1 : -1];
typedef char CCArea_treeLeavesByY_at_0x588[offsetof(CCArea, treeLeavesByY) == 0x588 ? 1 : -1];
typedef char CCArea_treeLeavesByX_at_0x598[offsetof(CCArea, treeLeavesByX) == 0x598 ? 1 : -1];
typedef char CCArea_queryResult_at_0x5A8[offsetof(CCArea, queryResult) == 0x5A8 ? 1 : -1];
typedef char CCArea_leafPool_at_0x5B8[offsetof(CCArea, leafPool) == 0x5B8 ? 1 : -1];
typedef char CCArea_branchPool_at_0x5C8[offsetof(CCArea, branchPool) == 0x5C8 ? 1 : -1];
typedef char CCArea_treeNodesUsed_at_0x5D8[offsetof(CCArea, treeNodesUsed) == 0x5D8 ? 1 : -1];
typedef char CCArea_frameEffects_at_0x5F4[offsetof(CCArea, frameEffects) == 0x5F4 ? 1 : -1];
typedef char CCArea_ownedObjects_at_0x5F8[offsetof(CCArea, ownedObjects) == 0x5F8 ? 1 : -1];
typedef char CCArea_unk608_at_0x608[offsetof(CCArea, unk608) == 0x608 ? 1 : -1];
typedef char CCArea_lastPartyRooms_at_0x60C[offsetof(CCArea, lastPartyRooms) == 0x60C ? 1 : -1];
typedef char CCArea_partyRooms_at_0x61C[offsetof(CCArea, partyRooms) == 0x61C ? 1 : -1];
typedef char CCArea_scene_at_0x62C[offsetof(CCArea, scene) == 0x62C ? 1 : -1];
typedef char CCArea_physicsTriggerReport_at_0x630[offsetof(CCArea, physicsTriggerReport) == 0x630 ? 1 : -1];
typedef char CCArea_chunkManager_658_at_0x658[offsetof(CCArea, chunkManager_658) == 0x658 ? 1 : -1];
typedef char CCArea_effectList_at_0x65C[offsetof(CCArea, effectList) == 0x65C ? 1 : -1];
typedef char CCArea_staticObjectIds_at_0x670[offsetof(CCArea, staticObjectIds) == 0x670 ? 1 : -1];
typedef char CCArea_creatures_at_0x680[offsetof(CCArea, creatures) == 0x680 ? 1 : -1];
typedef char CCArea_objectIds_at_0x690[offsetof(CCArea, objectIds) == 0x690 ? 1 : -1];
typedef char CCArea_colorCurveName_at_0x6B8[offsetof(CCArea, colorCurveName) == 0x6B8 ? 1 : -1];
typedef char CCArea_pooledVfx_at_0x6D8[offsetof(CCArea, pooledVfx) == 0x6D8 ? 1 : -1];
typedef char CCArea_size_0x6E8[sizeof(CCArea) == 0x6E8 ? 1 : -1];
