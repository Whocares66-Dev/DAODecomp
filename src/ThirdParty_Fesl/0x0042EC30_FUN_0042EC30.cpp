namespace DirtySDK { struct TelemApiRef; void TelemApiStop(TelemApiRef*); }
struct FeslResult { void FUN_0042E390(void*); };
struct FeslService { virtual FeslResult* Get(); };
struct FeslManager { virtual void unused(); virtual FeslService* Get(); };
extern FeslManager* DAT_00C1D9E4;
struct FeslState { int unk0; DirtySDK::TelemApiRef* unk4; int unk8; };
// Stops telemetry and updates its state after notifying the service.
// FUNCTION: 0x0042EC30
void __fastcall FUN_0042EC30(FeslState* state) {
    DirtySDK::TelemApiStop(state->unk4);
    if (DAT_00C1D9E4->Get() && DAT_00C1D9E4->Get()->Get()) {
        DAT_00C1D9E4->Get()->Get()->FUN_0042E390((char*)state - 8);
    }
    state->unk8 = 2;
}
