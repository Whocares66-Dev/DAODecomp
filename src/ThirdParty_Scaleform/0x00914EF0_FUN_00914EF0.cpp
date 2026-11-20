// Invokes the callback associated with the object at offset 8, then stores -2.
// FUNCTION: 0x00914EF0
void __fastcall FUN_00914EF0(int* object) {
    int* handler = (int*)object[2];
    if (handler) {
        typedef void (__fastcall *Callback)(int*, int);
        Callback* callbacks = (Callback*)handler[2];
        callbacks[1](handler, 0);
    }
    object[0] = -2;
}
