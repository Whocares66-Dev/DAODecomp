struct Entries { char* end; char* begin; int pad[2]; char** pages; int count; };
struct Block { int pad[2]; Entries entries; };
struct State { int pad[6]; Block* block; int pad1c; unsigned position; };
__forceinline char* lookup(Entries* b, unsigned index) {
    char* result = 0;
    if (index <= (unsigned)(((b->end - b->begin) >> 4) + (b->count - 1) * 32))
        result = b->pages[index >> 5] + (index & 31) * 16;
    return result;
}
// Finds an entry at a position relative to the current position.
// FUNCTION: 0x00983430
char* __fastcall FUN_00983430(State* self, void*, unsigned offset) {
    return lookup(&self->block->entries, self->position - offset);
}
