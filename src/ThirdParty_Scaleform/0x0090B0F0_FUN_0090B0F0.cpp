// Calls the wrapped object's third virtual method when it exists.
// FUNCTION: 0x0090B0F0
void __fastcall FUN_0090B0F0(int* context) {
    if (context[0]) {
        int* object = (int*)context[0];
        typedef void (__thiscall *Method)(int*, int);
        ((Method)(*(int**)object)[2])(object, context[1]);
    }
}
