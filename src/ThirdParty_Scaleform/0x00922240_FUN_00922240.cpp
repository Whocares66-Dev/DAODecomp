class ScaleformUnknown { public: int FUN_00985120(); };
class GFxEditTextCharacter {
public:
    char pad0[0x9c];
    char* unk9C;
    int FUN_00922240();
};
// Returns the value from the associated object's embedded state, if present.
// FUNCTION: 0x00922240
int GFxEditTextCharacter::FUN_00922240() {
    char* p = *(char**)(unk9C + 0x11c);
    if (p) {
        char* q = *(char**)(p + 0x1c);
        if (q) {
            void** v = *(void***)(q + 8);
            ((void (__fastcall*)(void*))v[0])(q);
            int result = ((ScaleformUnknown*)(q + 0x1c))->FUN_00985120();
            v = *(void***)(q + 8);
            ((void (__fastcall*)(void*, int))v[1])(q, 0);
            return result;
        }
    }
    return 0;
}
