#include "AttackRecord.h"
#include "CastRecord.h"

class CCCreature;
class CCommand;

namespace std {
class wostream;
wostream& operator<<(wostream& s, const char* text);
class ios_base {
public:
    int pad0[0x28 / 4];
    void* streamBuffer;
    void clear(int state, bool reraise);
};

template<class T> class char_traits;
template<class T> class allocator;
template<class T, class Traits = char_traits<T>, class Alloc = allocator<T> > class basic_stringstream {
public:
    basic_stringstream();
    int* vbtable;
    int pad0[33];
    wstring FUN_004D2660();
    ~basic_stringstream();
};

class wostream {
public:
    int pad0[1];
};
}

class CDataArrays {
public:
    int GetObject(unsigned int index);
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

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();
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
    SEffectsHolder effects;
    int pad1[(0xa30 - 0x74) / 4];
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
namespace ECBase { class ECString { int pad0[7]; }; }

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
    std::basic_stringstream<wchar_t> ss;
    // The stream's virtual base offset is the second entry of its vbtable.
    std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vbtable[1]);
    int state = ios->streamBuffer ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)((char*)&ss + 8), "Server: Clearing Command (Generic)");
    object->DebugTraceByTag(0x20, object->tagText, ss.FUN_004D2660());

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
        AnimBase* anim = creature->effects.GetAnimation();
        if (anim != 0) {
            anim->unkE8 = 0;
            anim->unkE9 = 0;
            anim->unkEA = 0;
        }
    }
    object->NoOp();
    return 1;
}
