// Candidate for 0x006B3620 CCCreature::SEffectsHolder_OnDeath.

#include "MovementPath.h"  // verified class header (tools/adopt.py)
class LookAt {
public:
    void ResetToNeutralNoRestart();
};



class MovementController {
public:
    void HardStop();
    char pad[0x100];
};

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void SEffectsHolder_OnDeath();
};

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual int GetArea();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void UpdateAILevel();

    LookAt* GetLookAt();
    int GetDecayBehaviour();
    MovementPath* Movement();
    int RefreshTriggerMembership(void* oldPos, void* newPos);

    int pad0[(0x70 - 4) / 4];
    SEffectsHolder effects;  // 0x070
    char pad1[0x7C0 - 0x74];
    MovementPath* movementPath;  // 0x7C0 (stand-in)
    char pad2[0xA30 - 0x7C4];
    MovementController movementController;  // 0xA30
};

__declspec(noinline) MovementPath* CCCreature::Movement() { return movementPath; }

// FUNCTION: 0x006B3620
void SEffectsHolder::SEffectsHolder_OnDeath()
{
    CCCreature* self = (CCCreature*)((char*)this - 0x70);
    LookAt* look = self->GetLookAt();
    look->ResetToNeutralNoRestart();
    ((MovementController*)((char*)this + 0x9C0))->HardStop();
    if (self->GetDecayBehaviour() != 2)
    {
        if (self->Movement() != 0)
        {
            self->Movement()->LiftObstacle();
        }
    }
    if (self->GetArea() != 0)
    {
        self->RefreshTriggerMembership((char*)this + 0xB0, (char*)this + 0xB0);
    }
    self->UpdateAILevel();
}
