struct Obj {
    unsigned char state;
    unsigned char pad[3];
    unsigned result;
    unsigned FUN_00983C00(Obj* other);
    void FUN_00983360();
    void FUN_0092FB90(Obj* value, Obj* other);
};
// Forwards a value into two objects and finalizes the receiver when its state is at least five.
// FUNCTION: 0x0092FB90
void Obj::FUN_0092FB90(Obj* value, Obj* other) {
    unsigned result = other->FUN_00983C00(value);
    result |= FUN_00983C00(value);
    if (state >= 5)
        FUN_00983360();
    this->result = result;
    state = 4;
}
