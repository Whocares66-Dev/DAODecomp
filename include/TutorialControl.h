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
    void ClearPendingFlag();                       // 0x007CD350 (folded setter: b84 = 0)
    void SetEnabled(bool enabled);                 // 0x00692E60

    SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                         SmartData::IndexedPointerMemberLookup> attr58; // +0x58
    SmartData::Attribute<bool> attr74;                                  // +0x74
    unsigned char b84;                                                  // +0x84
    char pad_0085[3];                                                   // +0x85
    int i88;                                                            // +0x88
    SmartData::Attribute<int> attr8c;                                   // +0x8C
    int i9c;                                                            // +0x9C
    int ia0;                                                            // +0xA0

  private:
    void InsertTutorial(Tutorial *tutorial, ECBase::ECString &resRef, unsigned int index);
};
typedef char TutorialControl_off_attr58[offsetof(TutorialControl, attr58) == 0x58 ? 1 : -1];
typedef char TutorialControl_off_attr74[offsetof(TutorialControl, attr74) == 0x74 ? 1 : -1];
typedef char TutorialControl_off_b84[offsetof(TutorialControl, b84) == 0x84 ? 1 : -1];
typedef char TutorialControl_off_i88[offsetof(TutorialControl, i88) == 0x88 ? 1 : -1];
typedef char TutorialControl_off_attr8c[offsetof(TutorialControl, attr8c) == 0x8C ? 1 : -1];
typedef char TutorialControl_off_i9c[offsetof(TutorialControl, i9c) == 0x9C ? 1 : -1];
typedef char TutorialControl_off_ia0[offsetof(TutorialControl, ia0) == 0xA0 ? 1 : -1];
