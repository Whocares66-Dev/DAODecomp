typedef struct { void* unk0; void* unk4; unsigned (__thiscall *unk8)(void*); } ClockVtable;
extern struct { ClockVtable* unk0; } DAT_00BF1DD4;
typedef struct { int pad[20]; unsigned unk50; } FeslEntry;
typedef struct {
    int pad[7];
    unsigned unk1C;
    void FUN_004209F0(FeslEntry* entry, unsigned delay);
} FeslContext;
// Updates an entry delay and the earliest stored delay.
// FUNCTION: 0x004209F0
void FeslContext::FUN_004209F0(FeslEntry* entry, unsigned delay) {
    unsigned now = DAT_00BF1DD4.unk0->unk8(&DAT_00BF1DD4);
    entry->unk50 = now + delay;
    if (!unk1C || entry->unk50 < unk1C) unk1C = entry->unk50;
}








