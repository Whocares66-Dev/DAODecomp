struct FUNClass {
    int pad[2];
    int value;
    void FUN_009808A0();
};
struct FUNHolder { FUNClass* value; bool FUN_0092F9C0(const FUNHolder& other) const; };
// Compares values at +8, initializing the argument value when zero.
// FUNCTION: 0x0092F9C0
bool FUNHolder::FUN_0092F9C0(const FUNHolder& other) const {
    if (!other.value->value) other.value->FUN_009808A0();
    return value->value == other.value->value;
}
