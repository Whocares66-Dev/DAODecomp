struct FeslSub { void FUN_004433C0(int*); };
struct FeslState {
    int pad[2];
    FeslState* FUN_00443450();
    void FUN_00442970(int);
    void FUN_00443C30(int*);
};

// Copies the state at +0xE0 from the supplied object.
// FUNCTION: 0x00443C30
void FeslState::FUN_00443C30(int* value) {
    FeslState* state = (FeslState*)((char*)this + 8);
    if (state) {
        state->FUN_00443450();
    }
    if (value) {
        state->FUN_00442970((int)value);
        ((FeslSub*)((char*)state + 0xe0))->FUN_004433C0(value + 0x38);
    }
}
