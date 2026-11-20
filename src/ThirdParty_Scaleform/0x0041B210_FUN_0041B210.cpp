struct Allocator { virtual void unk00(); virtual void unk04(); virtual void Free(void*); };
struct Block { int unk0000[0x800]; Block* unk2000; };
struct State { int unk00[2]; void* unk08; Block* unk0C; };
extern State* DAT_00C1D998;
Allocator* FUN_00419210();
// Releases each block and the owning state.
// FUNCTION: 0x0041B210
void FUN_0041B210() {
    if (DAT_00C1D998) {
        Allocator* allocator = FUN_00419210();
        State* state = DAT_00C1D998;
        Block* block = state->unk0C;
        if (block) {
            do {
                Block* next = block->unk2000;
                allocator->Free(block);
                block = next;
            } while (block);
            state = DAT_00C1D998;
        }
        state->unk0C = 0;
        state->unk08 = 0;
        allocator->Free(state);
        DAT_00C1D998 = 0;
    }
}
