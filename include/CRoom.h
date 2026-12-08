#pragma once
// Drafted by tools/gen_headers.py for CRoom: verify and fix; every line is from
// what matched files prove. sizeof 0x380 (structs.csv / matched files), 0
// virtual slots own, 19 overrides.
#include "IRoomLayout.h"
#include "EC/ModelPlacementArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/SineFade.h"
#include "Multithreading/Event.h"
#include <stddef.h>
namespace EC { class ChunkManager; }
class IAreaLayout;
namespace Graphics
{
class IBaseObject;
}
namespace GraphicsStructures
{
class ConstructObjectTask;
}

class CRoom : public IRoomLayout
{
  public:
    virtual ~CRoom();        // override slot 0, 0x005D32F0 (body); deleting destructor
                             // at 0x005D3410
    virtual bool IsLoaded(); // override slot 1, 0x004137C0
    virtual bool LoadRml(const ResRef &filename, EC::ChunkManager *owner); // override slot 3, 0x005D3750
    virtual void Load(int index, IAreaLayout *layout,
                      bool background); // override slot 6, 0x005D2F00
    virtual void SetState(int state, EC::ChunkManager *chunks,
                          int unused);             // override slot 7, 0x005D31D0
    virtual void Unload(IAreaLayout *layout, int arg2);   // override slot 8, 0x005D30E0
    virtual int GetIndex();                        // override slot 9, 0x005D33D0
    virtual EC::ModelPlacementArray *GetModelPlacements();             // override slot 10, 0x005D33F0
    virtual int GetModelPlacementCount();          // override slot 11, 0x005D3400
    virtual bool CanSeeRoom(int roomNumber);       // override slot 21, 0x005D22E0
    virtual void SetSeen(int seen, int immediate); // override slot 22, 0x005D2210
    virtual void UpdateDarkness(float seconds);    // override slot 23, 0x005D2DF0
    virtual void Update(float seconds,
                        IAreaLayout *layout);                                     // override slot 24, 0x005D2E60
    virtual GraphicsStructures::SpeedTreeForest *GetCollisionTreeForest(); // override slot 25, 0x004137B0
    virtual GraphicsStructures::SpeedTreeForest *GetPlainTreeForest();     // override slot 26, 0x004137B0
    virtual float GetDarknessLevel();                                      // override slot 27, 0x005D33E0
    virtual void SetFadeEnabled(bool lit);                                 // override slot 28, 0x005D2100
    virtual void CountModelUses(void *counts);                             // override slot 30, 0x005D3430
    virtual void Show(bool shown);                                         // override slot 31, 0x005D2360
    void ApplyDarknessLevel(float level);                                  // 0x005D2800
    CRoom(int index, int roomNumber);                                      // 0x005D35C0
    void DeleteObjectTasks();                                              // 0x005D2B20
    void DiscardPendingObjects(IAreaLayout *layout);                              // 0x005D2D60
    void QueueObjectTasks();                                               // 0x005D2B80
    bool SeesRoom(CRoom *otherRoom);                                       // 0x00A285D0
    void SetModelHandle(unsigned int index,
                        Graphics::IBaseObject *value); // 0x005D1FA0
    void StartDarknessFade(int seen, int immediate);   // 0x005D2150
    void TakeInObjects(EC::ChunkManager *layout);      // 0x005D2970
    unsigned int ResetPendingObjects();                // 0x005D2880
    bool EnsurePoolId(int index);                      // 0x00722AE0

    // +0x00..+0x2E0 is IRoomLayout (seenState +0x100, loadState +0x264,
    // requestedState +0x268 are its members)
    Multithreading::Event pendingEvent;                                        // +0x2E0, constructed at 0x005D3605
    ECBase::ECDynArray<GraphicsStructures::ConstructObjectTask *> objectTasks; // +0x2E4, built at 0x005D3616
    unsigned char fadeEnabled;                                                 // +0x2F4 structs.csv
    char pad_02F5[0x3];                                                        // +0x2F5 nothing proves a field here
    ECBase::ECString rimName; // +0x2F8, assigned by ECString::operator= at 0x005D3723
    int unk314;               // +0x314, zeroed at 0x005D363B
    float unk318;             // +0x318, initialized to 1.0 at 0x005D3633
    char pad_031C[4];
    int index;                                                       // +0x320 structs.csv
    Graphics::IBaseObject **modelHandles;                            // +0x324 structs.csv
    Math::SineFade darknessFade;                                     // +0x328 structs.csv
    ECBase::ECDynArray<Graphics::IBaseObject *> pendingObjects; // +0x348 structs.csv
    EC::ModelPlacementArray modelPlacements;                         // +0x358, constructed at 0x005D3682
    float darknessLevel;                                             // +0x364 structs.csv
    unsigned char objectsPending;                                    // +0x368 structs.csv
    char pad_0369[0x3];                                              // +0x369 nothing proves a field here
    float appliedDarkness;                                           // +0x36C structs.csv
    bool shown;                                                      // +0x370 structs.csv
    unsigned char loadingInBackground;                               // +0x371 structs.csv
    char pad_0372[0xE];                                              // +0x372 to the end, nothing proves a field
};
typedef char CRoom_off_pendingEvent[offsetof(CRoom, pendingEvent) == 0x2E0 ? 1 : -1];
typedef char CRoom_off_objectTasks[offsetof(CRoom, objectTasks) == 0x2E4 ? 1 : -1];
typedef char CRoom_off_fadeEnabled[offsetof(CRoom, fadeEnabled) == 0x2F4 ? 1 : -1];
typedef char CRoom_off_rimName[offsetof(CRoom, rimName) == 0x2F8 ? 1 : -1];
typedef char CRoom_off_unk314[offsetof(CRoom, unk314) == 0x314 ? 1 : -1];
typedef char CRoom_off_unk318[offsetof(CRoom, unk318) == 0x318 ? 1 : -1];
typedef char CRoom_off_index[offsetof(CRoom, index) == 0x320 ? 1 : -1];
typedef char CRoom_off_modelHandles[offsetof(CRoom, modelHandles) == 0x324 ? 1 : -1];
typedef char CRoom_off_darknessFade[offsetof(CRoom, darknessFade) == 0x328 ? 1 : -1];
typedef char CRoom_off_pendingObjects[offsetof(CRoom, pendingObjects) == 0x348 ? 1 : -1];
typedef char CRoom_off_modelPlacements[offsetof(CRoom, modelPlacements) == 0x358 ? 1 : -1];
typedef char CRoom_off_darknessLevel[offsetof(CRoom, darknessLevel) == 0x364 ? 1 : -1];
typedef char CRoom_off_objectsPending[offsetof(CRoom, objectsPending) == 0x368 ? 1 : -1];
typedef char CRoom_off_appliedDarkness[offsetof(CRoom, appliedDarkness) == 0x36C ? 1 : -1];
typedef char CRoom_off_shown[offsetof(CRoom, shown) == 0x370 ? 1 : -1];
typedef char CRoom_off_loadingInBackground[offsetof(CRoom, loadingInBackground) == 0x371 ? 1 : -1];
typedef char CRoom_size[sizeof(CRoom) == 0x380 ? 1 : -1];

// Free functions defined in CRoom.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace EC
{
void GetRoomResourceSizes(int, ::ECBase::ECString *, bool, int *, int *);
} // namespace EC
