struct BufferState { char pad[0x18]; unsigned char a; unsigned char b; };
struct FUN_00990BB0_This {
    char pad[0x1c];
    BufferState* state;
    void FUN_00990BB0(int unused);
};
// Forwards clearing two state bytes on the object at +0x1c.
// FUNCTION: 0x00990BB0
void FUN_00990BB0_This::FUN_00990BB0(int unused) {
    BufferState* state = this->state;
    if (state != 0) {
        state->a = 0;
        state->b = 0;
    }
}
