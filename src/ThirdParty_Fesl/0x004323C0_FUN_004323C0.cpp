namespace DirtySDK { void NetConnIdle(); }
// Runs network idle processing and invokes two virtual callbacks.
// FUNCTION: 0x004323C0
void __fastcall FUN_004323C0(void* object)
{
    void* state = *(void**)((char*)object + 4);
    if (state) {
        if (!(*((unsigned char*)state + 0x12c) & 2))
            DirtySDK::NetConnIdle();
        void* callback = *(void**)((char*)*(void**)((char*)object + 4) + 0x24);
        if (callback)
            (*(void (__fastcall ***)(void*))callback)[3](callback);
    }
    (*(void (__fastcall ***)(void*))object)[40](object);
}
