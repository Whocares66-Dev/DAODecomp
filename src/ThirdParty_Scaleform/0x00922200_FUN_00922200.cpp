class GFxEditTextCharacter {
    int pad0[0x9c/4];
    void* unk9C;
public:
    int FUN_00922200();
};

// Returns the wrapped object's value after invoking its access callbacks.
// FUNCTION: 0x00922200
int GFxEditTextCharacter::FUN_00922200()
{
    void* p = *(void**)((char*)unk9C + 0x11c);
    if (p) {
        void* q = *(void**)((char*)p + 0x1c);
        if (q) {
            void** callbacks = *(void***)((char*)q + 8);
            ((void (__thiscall *)(void*))callbacks[0])(q);
            int value = *(int*)((char*)q + 0x38);
            callbacks = *(void***)((char*)q + 8);
            ((void (__fastcall *)(void*, int))callbacks[1])(q, 0);
            return value;
        }
    }
    return -1;
}
