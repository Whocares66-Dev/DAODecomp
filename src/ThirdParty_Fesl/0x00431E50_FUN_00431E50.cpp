typedef struct { char pad[0x74]; int unk74; } FeslState;
typedef struct { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC(void*, void*); } FeslHandler;
typedef struct { char pad[0x33c0]; FeslHandler* unk33C0; } FeslContext;
typedef struct { char pad[0xc4]; int unkC4; char padC8[0x2c]; FeslContext* unkF4; void FUN_00430210(); } FeslManager;
extern FeslManager* DAT_00C1D9E4;
typedef struct { int unk0; FeslState* unk4; int unk8[2]; int unk10; bool unk14; void FUN_00431E50(int); } FeslObject;
// Updates the state and dispatches the pending operation when available.
// FUNCTION: 0x00431E50
void FeslObject::FUN_00431E50(int unused) {
    FeslState* state = unk4;
    FeslManager* manager = DAT_00C1D9E4;
    state->unk74 = 4;
    if (manager->unkC4) {
        FeslContext* context = manager->unkF4;
        context->unk33C0->fC(&unk10, context);
        manager->FUN_00430210();
        unk14 = false;
    } else unk14 = true;
}
