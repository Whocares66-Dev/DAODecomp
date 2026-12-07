#pragma once
// AIMaster: the client's AI level and event manager (CClientExoApp +0x1AC). The
// one definition of the class. From the exe: 0xA0 bytes
// (CClientExoApp::Initialize 0x005DBC8D pushes 0xA0 before operator new, then
// the constructor 0x0064B2E0); no virtual functions. The constructor builds
// five LevelLists with __ehvec_ctor (0x14-byte elements,
// AIMaster::LevelList::LevelList 0x0064B290), the event queue
// (Container12::Container12 0x0067A850, a 4-byte head pointer to a 12-byte
// sentinel node), then new EffectsManager (8 bytes), CSCommandHandler and
// CSSubActionHandler.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "AIEventList.h"
#include <vector>
class Command;
class CVirtualMachineScript;

class CCObject;
class EffectsManager;
class CSCommandHandler;
class CSSubActionHandler;
class CAIEvent;
namespace Gff4
{
class BlockRef;
class RootedFile;
}
typedef unsigned int ObjectId;

class AIMaster
{
  public:
    // The nested class the exe's names show (AIMaster::LevelList::NextObject
    // 0x0064AC10, Remove 0x0064B210, ...).
    class LevelList
    {
      public:
        // The engine's vector helpers: free functions taking the vector in ecx,
        // declared as members (cf. CLAUDE.md).
        LevelList();
        CCObject *NextObject();
        int Remove(unsigned int objectId);
        int AddUnique(unsigned int objectId);
        ECBase::ECDynArray<unsigned int> objectIds;
        int cursor;
    };

    AIMaster();                                                                                      // 0x0064B2E0
    ~AIMaster();                                                                                     // 0x0064AF50
    int SetAILevel(CCObject *object, unsigned int level);                                            // 0x0064B400
    int ClearAILevel(CCObject *object);                                                                  // 0x0064B240
    int ForScript_SetAILevel(CCObject *object, unsigned int level);                                  // 0x0064B480
    int AddEventNow(int param_1, int param_2, int param_3, int param_4, int param_5, CVirtualMachineScript *param_6); // 0x0064A630
    int AddEventLater(int day, int time, int param_3, int param_4, int param_5,
                      CVirtualMachineScript *param_6); // 0x0064A740
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5,
                          CVirtualMachineScript *a6);                                    // 0x0064ACE0
    int EventPending(int param_1, int param_2);                         // 0x0064A850
    void *PopEvent();                                                   // 0x0064A8A0
    int StartCommand(CCObject *object, Command *command);                      // 0x0064A500
    int EndCommand(CCObject *object, Command *command, int result, int extra); // 0x0064A510
    void ProcessEvent(CAIEvent **ev);                                   // 0x0064A8C0
    void WriteEventQueue(Gff4::BlockRef *saveRef);                                // 0x0064A9D0
    int Load(Gff4::BlockRef *save);                                     // 0x0064AAD0
    void ClearEvents();                                                 // 0x0064AC80
    int DeliverNow(ObjectId callerId, ObjectId targetId, int kind,
                   CVirtualMachineScript *data); // 0x0064AD80
    void UpdateState(int param_1, int param_2,
                     unsigned char param_3);      // 0x0064AE30
    void Update(unsigned char param_1);           // 0x0064AF00
    void UpdateObjects();                         // 0x0064B010
    void DeleteEventData(int type, void *data);   // 0x0064A520
    static int DefineSaveStruct(Gff4::RootedFile *gffSchema); // 0x0064B4D0
    void RefreshPerceptionForGroupChange(unsigned int groupA,
                                         unsigned int groupB); // 0x0064B750
    void AppendCommaText(const ECBase::ECString &text);        // 0x006705F0

    LevelList levelLists[5];              // +0x0: __ehvec_ctor 0x0064B31A
    AIEventList eventQueue;               // +0x64: 0x0064B32A
    EffectsManager *effectsManager;       // +0x68: 0x0064B371
    CSCommandHandler *commandHandler;     // +0x6C: 0x0064B39E
    CSSubActionHandler *subActionHandler; // +0x70: 0x0064B3D3
    int recordScriptNames;                // +0x74: zeroed 0x0064B337
    ECBase::ECString scriptNames;         // +0x78: 0x0064B33E
    int unk94;                            // +0x94
    int unk98;                            // +0x98
    int unk9C;                            // +0x9C
};
