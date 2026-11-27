#pragma once
#include "NoWinClassMacros.h"
// ArmyControl: sizeof 0xB8 (structs.csv), inherits from SmartData::SmartObject (vftable 0x00B1517C).
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "Messages/ClassInfo.h"
#include <vector>
#include <stddef.h>

class ArmyInfo;
class UsePlotActionMessage;

class ArmyControl : public SmartData::SmartObject {
public:
    ArmyControl();                                      // 0x006FD580
    static Messages::ClassInfo* StaticClassInfo();
    virtual Messages::ClassInfo* GetClassInfo();        // override slot 0, 0x006FD5B0
    virtual SmartData::SmartObject* Clone();            // override slot 1, 0x006FDB70
    virtual int RegisterClass();                        // override slot 2, 0x006FD5E0
    virtual void RegisterMessageHandlers();             // override slot 3, 0x006FCF30
    virtual ~ArmyControl();                             // override slot 4, 0x006FD580

    void LoadArmyInfosFromGda();                        // 0x006FDA30
    void RegisterHandler_UsePlotActionMessage();        // 0x006FC730
    bool HandleMessage(const UsePlotActionMessage& message);
    bool HandleMessage_UsePlotActionMessage(const UsePlotActionMessage& message);

    std::vector<ArmyInfo*> armyInfos;                   // +0x58
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup> armies;  // +0x68
    SmartData::Attribute<int> actionSet;                // +0x84
    SmartData::Attribute<bool> enabled;                 // +0x94
    SmartData::Attribute<bool> newActionSet;            // +0xA4
    ArmyInfo* defaultArmyInfo;                          // +0xB4
};

typedef char ArmyControl_off_armyInfos[offsetof(ArmyControl, armyInfos) == 0x58 ? 1 : -1];
typedef char ArmyControl_off_armies[offsetof(ArmyControl, armies) == 0x68 ? 1 : -1];
typedef char ArmyControl_off_actionSet[offsetof(ArmyControl, actionSet) == 0x84 ? 1 : -1];
typedef char ArmyControl_off_enabled[offsetof(ArmyControl, enabled) == 0x94 ? 1 : -1];
typedef char ArmyControl_off_newActionSet[offsetof(ArmyControl, newActionSet) == 0xA4 ? 1 : -1];
typedef char ArmyControl_off_defaultArmyInfo[offsetof(ArmyControl, defaultArmyInfo) == 0xB4 ? 1 : -1];
typedef char ArmyControl_size[sizeof(ArmyControl) == 0xB8 ? 1 : -1];
