// FUN_00427130 is called with the second argument as this and the first on the stack.
struct FeslObject {
    void FUN_00427130(void* value);
};

// Forwards the first argument to FUN_00427130 on the second argument.
// FUNCTION: 0x00427490
void __cdecl FUN_00427490(void* value, FeslObject* object) {
    object->FUN_00427130(value);
}
