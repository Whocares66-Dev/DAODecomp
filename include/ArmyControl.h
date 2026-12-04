#pragma once
#include "NoWinClassMacros.h"
// ArmyControl: sizeof 0xB8 (structs.csv), inherits from SmartData::SmartObject
// (vftable 0x00B1517C).
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "Messages/ClassInfo.h"
#include <vector>
#include <stddef.h>
#include "ArmyInfo.h"

class ArmyInfo;
class UsePlotActionMessage;
namespace Gff4
{
class BlockRef;
class RootedFile;
} // namespace Gff4

class ArmyControl : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x006FC3C0

    ArmyControl();                               // 0x006FD580
    ArmyControl(const ArmyControl &other);       // 0x006FD960
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x006FD8B0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x006FDF60
    virtual void RegisterClass();                // override slot 2, 0x006FD8C0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x006FCF30
    virtual ~ArmyControl();                      // override slot 4, 0x006FDFD0

    bool HandleMessage(const UsePlotActionMessage &message);
    bool HandleMessage_UsePlotActionMessage(const UsePlotActionMessage &message); // 0x006FC480
    void RegisterHandler_UsePlotActionMessage();                                  // 0x006FC730
    int UpdateCooldowns(float dt);                                                // 0x006FC7B0
    ArmyInfo *FindArmyInfoById(unsigned int id);                                  // 0x006FCA50
    ArmyInfo *LookupArmyInfo(unsigned int id);                                    // 0x006FCAD0
    void WriteToSave(void *saveStruct);                                           // 0x006FCAE0
    void ForScript_SetPlotActionsEnabled(bool value);                             // 0x006FC450
    void ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int eventType, int sourceId, int targetId,
                                         ECBase::ECString str); // 0x006FCF40
    unsigned int ForScript_GetPlotActionState(unsigned int id); // 0x006FD020
    void ForScript_SetPlotActionCount(unsigned int id,
                                      unsigned int count);             // 0x006FD050
    int ForScript_GetPlotActionCount(unsigned int id);                 // 0x006FD080
    void ForScript_SetPlotActionState(unsigned int id, int value);     // 0x006FD150
    void LoadArmyInfosFromGda();                                       // 0x006FDA30
    void ForScript_SetPlotActionSet(int value);                        // 0x006FDB40
    void ReadFromSave(Gff4::BlockRef *saveStruct);                     // 0x006FDCF0
    static unsigned int __cdecl SaveSchema(Gff4::RootedFile *builder); // 0x006FE100

    ECBase::ECDynArray<ArmyInfo *> armyInfos; // +0x58
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                         SmartData::IndexedPointerMemberLookup> armies; // +0x68
    SmartData::Attribute<int> actionSet;                                // +0x84
    SmartData::Attribute<bool> enabled;                                 // +0x94
    SmartData::Attribute<bool> newActionSet;                            // +0xA4
    ArmyInfo *defaultArmyInfo;                                          // +0xB4
};

typedef char ArmyControl_off_armyInfos[offsetof(ArmyControl, armyInfos) == 0x58 ? 1 : -1];
typedef char ArmyControl_off_armies[offsetof(ArmyControl, armies) == 0x68 ? 1 : -1];
typedef char ArmyControl_off_actionSet[offsetof(ArmyControl, actionSet) == 0x84 ? 1 : -1];
typedef char ArmyControl_off_enabled[offsetof(ArmyControl, enabled) == 0x94 ? 1 : -1];
typedef char ArmyControl_off_newActionSet[offsetof(ArmyControl, newActionSet) == 0xA4 ? 1 : -1];
typedef char ArmyControl_off_defaultArmyInfo[offsetof(ArmyControl, defaultArmyInfo) == 0xB4 ? 1 : -1];
typedef char ArmyControl_size[sizeof(ArmyControl) == 0xB8 ? 1 : -1];
