#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>
#include "Tutorial.h"

class Tutorial;
class ConsumeTutorialMessage;
class CScriptEvent;

class TutorialControl : public SmartData::SmartObject
{
  public:
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo(); // 0x00692E00
    virtual Messages::ClassInfo *GetClassInfo();   // override slot 0, 0x00693C60
    virtual SmartData::SmartObject *Clone();       // override slot 1, 0x00694180
    virtual void RegisterClass();                  // override slot 2, 0x00693C70
    virtual void RegisterMessageHandlers();        // override slot 3, 0x00693950
    virtual ~TutorialControl();                    // override slot 4, 0x00693DE0 (deleting
                                                   // 0x006941F0)

    TutorialControl();                                                                // 0x006939E0
    TutorialControl(const TutorialControl &other);                                    // 0x00693D10
    void AddTutorial(ECBase::ECString guid, int flag);                                // 0x00693F10
    void ForScript_BeginTrainingStep(int a, int b, int c);                            // 0x00693190
    void ForScript_SetTrainingMode(int mode);                                         // 0x00692E90
    bool HandleMessage_ConsumeTutorialMessage(const ConsumeTutorialMessage &message); // 0x00693630
    bool HandleMessage(const ::ConsumeTutorialMessage &message);
    void RefreshPopup();                           // 0x006931E0
    void RegisterHandler_ConsumeTutorialMessage(); // 0x006938D0
    void SendEvent(int type, CScriptEvent *ev);    // 0x00693290
    void ClearPendingFlag();                       // 0x007CD350 (folded setter: pausedByTutorial = 0)
    void SetEnabled(bool enabled);                 // 0x00692E60

    SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                         SmartData::IndexedPointerMemberLookup> pendingList; // +0x58
    SmartData::Attribute<bool> enabled;                                      // +0x74
    unsigned char pausedByTutorial;                                          // +0x84
    char pad_0085[3];                                                        // +0x85
    int trainingMode;                                                        // +0x88 (0 when inactive)
    SmartData::Attribute<int> trainingStep;                                  // +0x8C
    int waitEventKind;                                                       // +0x9C
    int waitEventArg;                                                        // +0xA0

  private:
    void InsertTutorial(Tutorial *tutorial, ECBase::ECString &resRef, unsigned int index);
};
typedef char TutorialControl_off_pendingList[offsetof(TutorialControl, pendingList) == 0x58 ? 1 : -1];
typedef char TutorialControl_off_enabled[offsetof(TutorialControl, enabled) == 0x74 ? 1 : -1];
typedef char TutorialControl_off_pausedByTutorial[offsetof(TutorialControl, pausedByTutorial) == 0x84 ? 1 : -1];
typedef char TutorialControl_off_trainingMode[offsetof(TutorialControl, trainingMode) == 0x88 ? 1 : -1];
typedef char TutorialControl_off_trainingStep[offsetof(TutorialControl, trainingStep) == 0x8C ? 1 : -1];
typedef char TutorialControl_off_waitEventKind[offsetof(TutorialControl, waitEventKind) == 0x9C ? 1 : -1];
typedef char TutorialControl_off_waitEventArg[offsetof(TutorialControl, waitEventArg) == 0xA0 ? 1 : -1];
