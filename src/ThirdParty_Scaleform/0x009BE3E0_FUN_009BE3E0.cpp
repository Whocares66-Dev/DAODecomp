// Candidate for 0x009BE3E0 FUN_009BE3E0.

struct RefThingCtor { int FUN_00982CA0(char* param); };
struct Ent { float FUN_00983A20(char* param); };
struct Mgr { void FUN_00951460(int a, int b); };

struct State {
    char pad0[0x18];
    char* field18;
    char* FUN_00983430(unsigned offset);
};

Mgr* __fastcall FUN_00930D10(char* object);

// Looks up entries relative to the state's position and passes them on to the manager.
// FUNCTION: 0x009BE3E0
void FUN_009BE3E0(State* param_1)
{
    Mgr* m = FUN_00930D10(param_1->field18);
    m->FUN_00951460(((RefThingCtor*)param_1->FUN_00983430(0))->FUN_00982CA0(param_1->field18),
                    (int)((Ent*)param_1->FUN_00983430(1))->FUN_00983A20(param_1->field18));
}
