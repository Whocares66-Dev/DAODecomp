struct RefObj { int unk0[3]; int unkC; void FUN_009802B0(); };
struct Block { int pad0[2]; char* end; char* begin; int pad10[3]; int count; };
struct Buffer { char value; void FUN_00983360(); };
struct Entry { void FUN_00983980(void*, Block*, int); };
struct State { int unk0; Buffer* unk4; int unk8; int unkC; int unk10[2]; Block* block; int unk1C; Entry* FUN_00983430(unsigned); };
void __cdecl FUN_009A44B0(Block*, int, void*, int, int);
// Removes the last entry, clears its buffer, and releases the referenced object.
// FUNCTION: 0x009A4770
void FUN_009A4770(State* volatile state) {
    State* self = state;
    if (self->unk1C >= 1) {
        self->FUN_00983430(0)->FUN_00983980((void*)&state, self->block, -1);
        Block* block = self->block;
        FUN_009A44B0(block, self->unk8, (void*)&state, self->unk1C - 1, ((block->end - block->begin) >> 4) + block->count * 32 - 36);
        Buffer* p = self->unk4;
        p->FUN_00983360();
        p->value = 0;
        RefObj* ref = (RefObj*)(State*&)state;
        if (--ref->unkC == 0) ref->FUN_009802B0();
    }
}


