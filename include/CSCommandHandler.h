#pragma once

#include "CCommandController.h"
inline CCommandController::~CCommandController()
{
}

#include "CommandPool.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#undef GetObject // CDataArrays::GetObject, not wingdi.h's GetObjectA
#include <C2DASource.h>
#include "CombatAnimTable.h"
#include <stddef.h>

class CSCommandHandler;
class CCObject;
class CCCreature;
class Command;
typedef int (CSCommandHandler::*CSEndHandler)(Command *, CCObject *);

class CSCommandHandler : public CCommandController
{
  public:
    virtual ~CSCommandHandler();                    // slot 0, 0x00745DD0
    virtual void Initialize();                      // override slot 1, 0x00747480
    virtual int Start(void *object, void *command); // override slot 2, 0x00742DA0
    virtual int End(void *object, void *command, int result,
                    int extra); // override slot 3, 0x00742190

    CSCommandHandler();                                            // 0x00746840
    Command *NewCommand();                                         // 0x007468C0
    int GetMovementMode(void *creature, unsigned int commandType); // 0x00745250
    static bool IsValidAbilityTarget(int userId, int targetId,
                                     char flags);                 // 0x00742E00
    int GetAbilityAutoDraw(CCCreature *creature, int ability);    // 0x00742F20
    void SendCommandComplete(Command *command, CCObject *object); // 0x00743DD0
    void ReleaseLookAtAndProjectiles(CCCreature *creature);       // 0x00745D70

    // Command start handlers (stored in startHandlers)
    int ExamineStart(Command *command, CCObject *object);           // 0x007421E0
    int TurnStart(Command *command, CCObject *object);              // 0x00742200
    int DropItemStart(Command *command, CCObject *object);          // 0x00742280
    int PickupItemStart(Command *command, CCObject *object);        // 0x007423C0
    int ForceFollowObjectStart(Command *command, CCObject *object); // 0x00742500
    int DefaultStart(Command *command, CCObject *object);           // 0x007425A0
    int DoFunctionStart(Command *command, CCObject *object);        // 0x007425B0
    int DoEventStart(Command *command, CCObject *object);           // 0x00742640
    int JumpToObjectStart(Command *command, CCObject *object);      // 0x007426D0
    int JumpToLocationStart(Command *command, CCObject *object);    // 0x00742770
    int SpeakStringStart(Command *command, CCObject *object);       // 0x00742810
    int SpeakStrrefStart(Command *command, CCObject *object);       // 0x007428B0
    int WaitStart(Command *command, CCObject *object);              // 0x00742950
    int SheathingStart(Command *command, CCObject *object);         // 0x007429F0
    int PlaySoundStart(Command *command, CCObject *object);         // 0x00742AD0
    int ExecuteEffectStart(Command *command, CCObject *object);     // 0x00742B70
    int FlyStart(Command *command, CCObject *object);               // 0x00742C30
    int AttackStart(Command *command, CCObject *object);            // 0x00742FD0
    int GiveItemStart(Command *command, CCObject *object);          // 0x00743290
    int TakeItemStart(Command *command, CCObject *object);          // 0x00743420
    int SwitchWeaponSetsStart(Command *command, CCObject *object);  // 0x00743570
    int InteractStart(Command *command, CCObject *object);          // 0x00743690
    int UseAbilityStart(Command *command, CCObject *object);        // 0x00743F50
    int PlayAnimationStart(Command *command, CCObject *object);     // 0x00744870
    int StartConversationStart(Command *command, CCObject *object); // 0x007452A0
    int MoveToLocationStart(Command *command, CCObject *object);    // 0x00745630
    int MoveToPointsStart(Command *command, CCObject *object);      // 0x007457C0
    int DriveStart(Command *command, CCObject *object);             // 0x00745870
    int UseObjectStart(Command *command, CCObject *object);         // 0x00745920
    int DeathblowStart(Command *command, CCObject *object);         // 0x00745E10
    int MoveToObjectStart(Command *command, CCObject *object);      // 0x00746F00

    // Command end handlers (stored in endHandlers)
    int EndShared(Command *command, CCObject *object);         // 0x00746900
    int AttackEnd(Command *command, CCObject *object);         // 0x00746B30
    int UseAbilityEnd(Command *command, CCObject *object);     // 0x00746BA0
    int MoveToLocationEnd(Command *command, CCObject *object); // 0x00746D60
    int MoveToPointsEnd(Command *command, CCObject *object);   // 0x00746DC0
    int MoveToObjectEnd(Command *command, CCObject *object);   // 0x00746DD0
    int TurnEnd(Command *command, CCObject *object);           // 0x00746E10
    int EquipItemEnd(Command *command, CCObject *object);      // 0x00746E70
    int PlayAnimationEnd(Command *command, CCObject *object);  // 0x00746E80
    int ExecuteEffectEnd(Command *command, CCObject *object);  // 0x00747250
    int InteractEnd(Command *command, CCObject *object);       // 0x007472E0
    int FlyEnd(Command *command, CCObject *object);            // 0x00747330
    int DeathblowEnd(Command *command, CCObject *object);      // 0x00747360

    // Folded start/end handler aliases installed by Initialize (separate
    // functions in source, ICF-folded in exe)
    int DefaultStart(Command *command,
                     void *object); // folded into DefaultStart (0x007425A0)
    int DefaultStart(void *command,
                     CCObject *object); // folded into DefaultStart (0x007425A0)
    int DefaultStart(void *command,
                     void *object); // folded into DefaultStart (0x007425A0)
    int MoveToObjectEnd(int *command,
                        CCObject *object); // folded into MoveToObjectEnd (0x00746DD0)
    int EquipItemEnd(void *command,
                     CCObject *object); // folded into EquipItemEnd (0x00746E70)
    int FUN_007421D0(Command *command,
                     CCObject *object); // folded Stub::ReturnTrue_8 (0x007421D0)
    int EquipItemStart(Command *command,
                       CCObject *object); // folded Stub::ReturnTrue_8 (0x007421D0)
    int UnequipItemStart(Command *command,
                         CCObject *object); // folded Stub::ReturnTrue_8 (0x007421D0)
    int AppearStart(Command *command,
                    CCObject *object); // folded Stub::ReturnZero_8 (0x00A21F90)
    int DisappearStart(Command *command,
                       CCObject *object); // folded Stub::ReturnZero_8 (0x00A21F90)

    CommandPool pool;                                    // +0x4 own, 13 files [width from tsv]
    unsigned short nextSequence;                         // +0x48 own, 5 files; also: uint16_t
                                                         // nextSequence (structs.csv, 1 files)
    char pad_004A[0x2];                                  // +0x4A unproven
    int endImmediate;                                    // +0x4C own, 5 files
    int endResult;                                       // +0x50 own, 5 files
    CSEndHandler *startHandlers;                         // +0x54 own, 4 files; also: CSStartHandler*
                                                         // startHandlers (own, 1 files)
    CSEndHandler *endHandlers;                           // +0x58 own, 2 files; also: void** endHandlers
                                                         // (own, 2 files)
    ECBase::ECDynArray<unsigned int> movingCommandTypes; // +0x5C own, 4 files
    CombatAnimTable combatAnimTable;                     // +0x6C own, 4 files [width from tsv]
};

typedef char CSCommandHandler_off_pool[offsetof(CSCommandHandler, pool) == 0x4 ? 1 : -1];
typedef char CSCommandHandler_off_nextSequence[offsetof(CSCommandHandler, nextSequence) == 0x48 ? 1 : -1];
typedef char CSCommandHandler_off_endImmediate[offsetof(CSCommandHandler, endImmediate) == 0x4C ? 1 : -1];
typedef char CSCommandHandler_off_endResult[offsetof(CSCommandHandler, endResult) == 0x50 ? 1 : -1];
typedef char CSCommandHandler_off_startHandlers[offsetof(CSCommandHandler, startHandlers) == 0x54 ? 1 : -1];
typedef char CSCommandHandler_off_endHandlers[offsetof(CSCommandHandler, endHandlers) == 0x58 ? 1 : -1];
typedef char CSCommandHandler_off_movingCommandTypes[offsetof(CSCommandHandler, movingCommandTypes) == 0x5C ? 1 : -1];
typedef char CSCommandHandler_off_combatAnimTable[offsetof(CSCommandHandler, combatAnimTable) == 0x6C ? 1 : -1];
typedef char CSCommandHandler_size[sizeof(CSCommandHandler) == 0xBC ? 1 : -1];
