// Function updates two adjacent flag bytes when bit 3 is set.
struct State {
    unsigned char pad[0x14d];
    unsigned char flags;
    unsigned char flags2;
};

// FUNCTION: 0x00990B90
void __fastcall FUN_00990B90(State* state) {
    unsigned char flags = state->flags;
    if (flags & 8) {
        flags &= 0xf7;
        state->flags = flags;
        state->flags2 |= 2;
    }
}
