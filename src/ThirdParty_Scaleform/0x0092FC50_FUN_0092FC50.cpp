struct ScaleformThing {
    int FUN_00983C00(int value);
    void FUN_00983360();
    void FUN_0092FC50(int value, ScaleformThing* other);
    unsigned char state;
    int result;
};

// Function computes a shifted result and updates the object's state.
// FUNCTION: 0x0092FC50
void ScaleformThing::FUN_0092FC50(int value, ScaleformThing* other) {
    int shift = other->FUN_00983C00(value);
    int result = FUN_00983C00(value);
    result >>= shift;
    if (state >= 5) {
        FUN_00983360();
    }
    this->result = result;
    state = 4;
}

