struct State { void FUN_00915D20(); unsigned char pad00[0x15]; unsigned char flag; unsigned char pad16[0x12]; int cursor; int end; unsigned char pad30[4]; int base; };
struct Reader { unsigned char pad00[0x30]; State inlineState; unsigned char pad310[0x310 - 0x30 - sizeof(State)]; State* state; void FUN_0091DA40(unsigned char* out, int count); };
struct Output { unsigned char value; void FUN_009CE1E0(Reader* reader, int count); };
void FUN_00915D20();
// FUNCTION: 0x009CE1E0
void Output::FUN_009CE1E0(Reader* reader, int count) {
    State* state = reader->state;
    if (state == 0) state = &reader->inlineState;
    state->flag = 0;
    if (state->end - state->cursor < 1) state->FUN_00915D20();
    unsigned char value = *(unsigned char*)(state->cursor + state->base);
    state->cursor++;
    this->value = value;
    reader->FUN_0091DA40(&this->value + 4, count);
}
