#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "AlertPool.h"
#include <vector>
#include <stddef.h>
#include "Alert.h"
namespace ECBase { class ECString; }
class Alert;

class Notifications : public SmartData::SmartObject
{
  public:
    virtual ~Notifications(); // override slot 4, 0x00629600
    // virtual ~Notifications();  // override slot 2 of the table at +8,
    // 0x00628DF0 (not declared: secondary table) virtual ~Notifications();  //
    // override slot 1 of the table at +28, 0x00628E00 (not declared: secondary
    // table) virtual ~Notifications();  // override slot 0 of the table at +32,
    // 0x00628DE0 (not declared: secondary table)
    void AddAbilityAlert(unsigned int objectID, unsigned int abilityId,
                         bool wasUber);                        // 0x00629DC0
    void AddCodexAlert(ECBase::ECString * entry, unsigned int flag); // 0x00629D00
    void AddConnectionLostAlert();                             // 0x00629B20
    void AddItemsReceived();                                   // 0x00629620
    void AddJournalAlert(ECBase::ECString * plot, ECBase::ECString * text, bool flag,
                         unsigned int count); // 0x00629CA0
    void AddMoney(int amount);                // 0x00629690
    void AddOfferAlert();                     // 0x00629AB0
    void AddScreenshotAlert(ECBase::ECString * a, ECBase::ECString * b,
                            unsigned int c);                // 0x00629C20
    void AddTacticsSlotAlert(int follower, int numTactics); // 0x00629870
    void AddUberAbilityAlert(int abilityId, unsigned int a2,
                             unsigned int a3);        // 0x006291C0
    void AddUberCodexAlert(ECBase::ECString *resref, ECBase::ECString *name); // 0x006290E0
    void AddUberQuestAlert(ECBase::ECString *questResRef, ECBase::ECString *questName,
                           int priority);                            // 0x00628FE0
    int FindByType(int type);                                        // 0x00628500
    void ForScript_ShowAreaUnlockedNotification(ECBase::ECString * a, ECBase::ECString * b);       // 0x00629360
    void ForScript_ShowSpecUnlockedNotification(unsigned int rowId); // 0x00628E10
    Alert *GetOrCreateByType(int type);                               // 0x00629B90
    void HideUberAlert();                                            // 0x00629E50
    Notifications();                                                 // 0x00629520
    void RemoveByType(int type);                                     // 0x00628970
    void SetLevelUp(unsigned int id, bool on);                       // 0x00629770
    void AddApprovalChange(int follower, int amount);                // 0x006298F0

    ECBase::ECDynArray<unsigned int> vec58; // +0x58 (built by ECDynArray<unsigned>::ECDynArray 0x00519A40)
    SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        alerts; // +0x68 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        uberAlerts; // +0x84 structs.csv
    AlertPool pool; // +0xA0
};
typedef char Notifications_off_vec58[offsetof(Notifications, vec58) == 0x58 ? 1 : -1];
typedef char Notifications_off_alerts[offsetof(Notifications, alerts) == 0x68 ? 1 : -1];
typedef char Notifications_off_uberAlerts[offsetof(Notifications, uberAlerts) == 0x84 ? 1 : -1];
typedef char Notifications_off_pool[offsetof(Notifications, pool) == 0xA0 ? 1 : -1];
