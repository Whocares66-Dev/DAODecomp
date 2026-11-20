struct RefCounted {
    int pad[17]; int refCount;
    char* FUN_009B5F30(int* value, int* delimiter);
};
// Holds a RefCounted for the duration of a call; released by FUN_009B5D80 (no destructor, so no EH frame).
struct FUN_009B5D70 {
    RefCounted* value;
    FUN_009B5D70(RefCounted* p);
};
__declspec(noinline) void __fastcall FUN_009B5D80(FUN_009B5D70* value) {
    --value->value->refCount;
}
bool __fastcall FUN_009B6520(int param_1);
extern int DAT_00AE32F0;
extern char DAT_00ADFF52;
struct GASArrayObject {
    char* vfunction2(int* param);
};

// FUNCTION: 0x009B6640
char* GASArrayObject::vfunction2(int* param) {
    RefCounted* value = (RefCounted*)((char*)this - 0x10);
    FUN_009B5D70 temporary(value);
    if (FUN_009B6520((int)value)) {
        FUN_009B5D80(&temporary);
        return &DAT_00ADFF52;
    }
    char* result = value->FUN_009B5F30(param, &DAT_00AE32F0);
    FUN_009B5D80(&temporary);
    return result;
}
