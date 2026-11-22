#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
// Isolate the record header's legacy string stand-in from the STL string.
#define wstring CastRecordString
#include "CastRecord.h"
#undef wstring
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "AttackRecord.h"
#include <windows.h>
#define inline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef inline
#undef GetObject
// The effects header's minimal vector predates the standard library declaration.
#define vector EffectsVector
#define GetFlag GetObject
#include "SEffectsHolder.h"
#undef GetFlag
#undef vector

class CCCreature;
class CCommand;

namespace std {
template<> wostream& operator<< <wchar_t, char_traits<wchar_t> >(wostream&, const char*);
}

class CommandTraceText : public std::wstring {
public:
    ~CommandTraceText();
};
class CommandTraceStream {
    int storage[34];
public:
    CommandTraceStream();
    ~CommandTraceStream();
    CommandTraceText GetText();
};
struct Vector3 {
    float x, y, z;

    __forceinline void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

class MovementController {
public:
    int pad0[0xc0 / 4];
    Vector3 moveTargetPoint;   // +0xC0, +0xC4, +0xC8
    int pad1[(0xd0 - 0xcc) / 4];
    int moveTargetId;           // +0xD0
    int pad2[(0xf4 - 0xd4) / 4];
    bool driven;                // +0xF4
    char pad3[0xf7 - 0xf5];
    bool aimAtStrikePoint;      // +0xF7
    bool hasMoveTarget;         // +0xF8
    void RequestStop();
    void SelectPrimaryPath();
};

class AnimBase {
public:
    int pad0[0xe8 / 4];
    unsigned char unkE8, unkE9, unkEA;
};

class CCCombatData {
public:
    char pad0[0x60];
    int aimLoopDuration;
    int attackDuration;

    __forceinline void SetAttackDuration(int duration) { attackDuration = duration; }
    __forceinline void SetAimLoopDuration(int duration) { aimLoopDuration = duration; }
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    char effects[sizeof(SEffectsHolder)];
    char pad1[0xa30 - 0x70 - sizeof(SEffectsHolder)];
    MovementController movementController;   // +0xA30
    int pad2[(0xc60 - 0xa30 - sizeof(MovementController)) / 4];
    CCCombatData* combatData;                      // +0xC60
    void ReleaseMeleeRingClaim(int targetId);
    void ResumeLookAt();
    void ResetTwitchCountdown(int initial);
    AttackRecord* GetMainHandAttackRecord();
    AttackRecord* GetOffHandAttackRecord();
    CastRecord* GetCastRecord();
};

class CurrentActionQueue;
class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    char pad4[0xb8 - 4];
    ECBase::ECString tagText;
    char padD4[0x2dc - 0xb8 - sizeof(ECBase::ECString)];
    CurrentActionQueue* currentActionQueue;
    void NoOp();
    __forceinline CurrentActionQueue* GetCurrentActionQueue() const { return currentActionQueue; }
    void DebugTraceByTag(int mask, const ECBase::ECString& tag, const std::wstring& message);
    void SetPreviousCommand(CCommand* command);
};

class CurrentActionQueue {
public:
    CCommand* currentCommand;
    __forceinline void Clear() { currentCommand = 0; }
    void ReleaseSubActions();
};

class CCommand {
public:
    int unk0;
    CDataArrays* data;
    int unk8;

    __forceinline CDataArrays* GetData() { return data; }
};

class Commands {
public:
    int pad0[0x4c / 4];
    int unk4C;
    int unk50;
    void SendCommandComplete(CCommand* command, CCObject* object);
    void ReleaseLookAtAndProjectiles(CCCreature* creature);
    int EndShared(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00746900
int Commands::EndShared(CCommand* command, CCObject* object)
{
    if (object == 0) {
        return 0;
    }
    CommandTraceStream ss;
    std::ios_base* ios = (std::ios_base*)((char*)&ss + (*(int**)&ss)[1]);
    int state = *(void**)((char*)ios + 0x28) ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)((char*)&ss + 8), "Server: Clearing Command (Generic)");
    object->DebugTraceByTag(0x20, object->tagText, ss.GetText());

    object->GetCurrentActionQueue()->ReleaseSubActions();
    object->GetCurrentActionQueue()->Clear();
    object->SetPreviousCommand(command);
    if (command->unk8 != 0) {
        SendCommandComplete(command, object);
    }
    CCCreature* creature = object->GetCreature();
    if (creature != 0) {
        MovementController* const movement = &creature->movementController;
        if (!creature->movementController.driven) {
            movement->RequestStop();
            movement->moveTargetId = -1;
            movement->aimAtStrikePoint = false;
            movement->moveTargetPoint.Set(0.0f, 0.0f, 0.0f);
            movement->hasMoveTarget = false;
        }
        movement->SelectPrimaryPath();
        int targetId = command->GetData()->GetObject(0);
        creature->ReleaseMeleeRingClaim(targetId);
        ReleaseLookAtAndProjectiles(creature);
        creature->combatData->SetAttackDuration(0);
        creature->combatData->SetAimLoopDuration(0);
        creature->ResumeLookAt();
        creature->ResetTwitchCountdown(0);
        AttackRecord* record = creature->GetMainHandAttackRecord();
        record->unk0 = 0;
        record->targetId = -1;
        record->effectId = -1;
        record = creature->GetOffHandAttackRecord();
        record->unk0 = 0;
        record->targetId = -1;
        record->effectId = -1;
        creature->GetCastRecord()->Reset();
        AnimBase* anim = (AnimBase*)((SEffectsHolder*)creature->effects)->GetAnimation();
        if (anim != 0) {
            anim->unkE8 = 0;
            anim->unkE9 = 0;
            anim->unkEA = 0;
        }
    }
    object->NoOp();
    return 1;
}
