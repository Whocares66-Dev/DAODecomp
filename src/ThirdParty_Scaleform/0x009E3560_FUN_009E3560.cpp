// Forwards stored values and an argument to a callback in slot 0x38.
typedef void (__thiscall *Callback)(void*, int, int, int, int);
// FUNCTION: 0x009E3560
void __fastcall FUN_009E3560(int* self, void*, void* target, int value) {
    Callback fn = (*(Callback**)target)[14];
    fn(target, self[2], self[0], *(int*)self[3], value);
}
