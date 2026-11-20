void FUN_00983360();

struct FUN_0092A5A0 {
    unsigned char state;
    void* value;
    void Set(void* param);
};

// Stores the supplied value and marks the object as state 4.
// FUNCTION: 0x0092A5A0
void FUN_0092A5A0::Set(void* param) {
    if (state >= 5) {
        FUN_00983360();
    }
    value = param;
    state = 4;
}
