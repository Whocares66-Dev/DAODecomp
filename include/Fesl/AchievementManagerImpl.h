#pragma once

#include "Fesl/AchievementManager.h"
#include "Fesl/FeslAlloc.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_0041CCB0.h"
#include "Fesl/AchievementManagerParameters.h"
#include "Fesl/ListenerList.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include <stddef.h>
#include <EASTL/list.h>
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/FeslUnknown_00438300.h"

class ServiceHubImpl;

namespace Fesl
{
class TxnPacket;

// 0x00440070 constructs a 0x110-byte manager with its listener bases at
// +4 and +8. 0x00440230 adjusts the latter by -8 before destruction.
class AchievementManagerImpl : public AchievementManager, public IdleListener, public ConnectionLifecycleListener
{
  public:
    explicit AchievementManagerImpl(::ServiceHubImpl *hub);       // 0x00440070
    virtual ~AchievementManagerImpl();                            // 0x00440450 (scalar deleting 0x00440880)
    virtual void AddListener(AchievementManagerListener *);       // 0x00440400
    virtual void RemoveListener(AchievementManagerListener *);    // 0x00440240
    virtual int GetStatus() const;                                // 0x00870300
    virtual void PrimarySlot10();                                 // 0x00440270
    virtual int ReadLocalAchievementData(char *buffer, int size); // 0x0043E780
    virtual void WriteLocalAchievementData(unsigned char *buffer, unsigned size); // 0x00437C80
    virtual int GetLocalAchievementDataSize() const;                              // 0x00437DC0
    virtual int GetOfflineAwardBufferSize() const;                                // 0x00437630
    virtual AchievementGroupList *PrimarySlot24();                                // 0x0043FD20
    virtual AchievementGroup *PrimarySlot28(const char *name);                    // 0x0043FD30
    virtual AchievementGrant *FindGrantByName(const char *name);                  // 0x0043B620
    virtual AchievementAwardList *GetAwards();                                    // 0x0043B8F0
    virtual AchievementAward *FindAwardByName(const char *name);                  // 0x0043B950
    virtual void RequestOwnedGrantsByGroup(const AchievementService::Owner *owners, unsigned count, const char **names,
                                           unsigned nameCount); // 0x0043C740
    virtual void RequestOwnedGrants(const AchievementService::Owner *owners, unsigned count, const char **names,
                                    unsigned nameCount); // 0x0043C840
    virtual AchievementGrantList *GetOwnedGrants();      // 0x00533030
    virtual void ClearOwnedGrants();                     // 0x00440410
    virtual void RequestOwnedAwardsByGroup(const AchievementService::Owner *owners, unsigned count, const char **names,
                                           unsigned nameCount); // 0x0043BE50
    virtual AchievementAwardList *GetOwnedAwards();             // 0x00537D70
    virtual void ClearOwnedAwards();                            // 0x00440430
    virtual void PrimarySlot54(const AchievementService::Owner *owner, const char **names,
                               unsigned count); // 0x0043E900
    virtual void UnsetAchievements(const AchievementService::Owner *owner, const char **names,
                                   unsigned count); // 0x0043D650
    virtual void EvalAchievements(const AchievementService::Owner *owner, const char **names,
                                  unsigned count); // 0x004377D0
    virtual void EvalAchievementsByGroup(const AchievementService::Owner *owner, const char **names,
                                         unsigned count); // 0x00437870
    virtual void PrimarySlot64(const AchievementService::Owner *owner, const char **names,
                               unsigned count); // 0x00437910
    virtual AchievementSource *GetClient()      // folded to 0x00818630
    {
        return &client;
    }

    virtual void Idle(int value);     // 0x00455850 (+4 base)
    virtual void vf08(int value);     // 0x00455850 (+8 base)
    virtual void vf0C();              // 0x005BDCF0
    virtual void vf10();              // 0x004420E0
    virtual void vf14();              // 0x005BDCF0
    virtual void vf18();              // 0x004411A0
    virtual void vf1C();              // 0x005BDCF0
    virtual void vf20(unsigned tick); // 0x00455850
    virtual int vf24();               // 0x00875210
    virtual int vf28();               // 0x004137B0
    virtual int vf2C();               // 0x00424040 folded with GetDemanglerType. Listener +0x44 reads error.
    virtual int vf30();               // 0x004137B0
    virtual void vf04();              // 0x00441F80 (slot 1 of the +8 base)
    int FUN_004419B0(const AchievementManagerParameters::OfflineAwardId *ids, unsigned count); // 0x004419B0
    int TranslateError(int status);                                                            // 0x00437650
    // 0x00437C20: unless state is 3, resets every group definition's unk60 (-1) and unk64 (0).
    void FUN_00437C20(int unused);
    void HandleGetAchievementGroupDefinitionsResponse(TxnPacket *response, int unused); // 0x00441B90
    void GetAchievementGroupDefinitions();                                              // 0x00441FE0
    void HandleSynchAchievementsResponse(TxnPacket *response, int unused);              // 0x00442090

    AchievementGroupEntry *FindGroup(const char *group);                                  // 0x00439C00
    void CollectOfflineGroupNames(const char ***out, unsigned *count);                    // 0x0043C480
    void FUN_00440600(const char ***names, int *count);                                   // 0x00440600
    void HandleGetAchievementDefinitionsByGroupResponse(TxnPacket *response, int unused); // 0x00441450
    void FUN_00441330(const AchievementDefinitionEntry &entry);                           // 0x00441330
    void UpsertEntry(const AchievementDefinitionEntry &entry);                            // 0x0043D000

    void HandleGetOwnerAchievementsResponse(TxnPacket *response, int unused);  // 0x0043BBD0
    void HandleUnsetAchievementsResponse(TxnPacket *, AchievementGrantList *); // 0x0043C940
    void FUN_0043D0E0(TxnPacket *response, int unused);                        // 0x0043D0E0
    void FUN_0043AF50(TxnPacket *response, int unused);                        // 0x0043AF50
    void FUN_0043B6F0();                                                       // 0x0043B6F0
    void RebuildGroupList();                                                   // 0x0043FB30
    void FUN_0043B390();                                                       // 0x0043B390
    void FUN_0043B9A0(TxnPacket *response, int unused);                        // 0x0043B9A0
    void HandleSetAchievementsResponse(TxnPacket *, AchievementGrantList *);   // 0x0043D390
    void OnAchievementStatusChange(TxnPacket *response, int unused);           // 0x0043DA00

    static void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    char pad0C[4];
    AchievementSource client;
    int lastStatus;
    ::ServiceHubImpl *serviceHub;
    int positivePointAwardCount; // +0x40
    int offlineAwardCount;       // +0x44, number of IDs passed to 0x004419B0
    int state;
    int error; // +0x4C
    AchievementGrantList granted;
    AchievementGroupList groupList;
    AchievementAwardList awards;
    AchievementGrantList ownedGrants;
    AchievementAwardList ownedAwards;
    ListenerList callbacks;
    GroupMap groups;
    eastl::list<FeslDateTime> dates;
    eastl::list<eastl::string> names;
    char pad10C[4];
};
} // namespace Fesl

// Free functions defined in AchievementManagerImpl.cpp, declared here once for all users.
namespace Fesl
{
class AchievementManagerImpl;
} // namespace Fesl
class ServiceHubImpl;

::Fesl::AchievementManagerImpl *FUN_004405D0(::ServiceHubImpl *);
