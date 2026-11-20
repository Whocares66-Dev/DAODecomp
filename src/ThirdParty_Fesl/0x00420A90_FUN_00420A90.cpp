struct FeslObject {
    int FUN_0041FC40(void*);
};
extern void* DAT_00BF1494;
namespace DirtySDK { int TagFieldGetNumber(int, int); }
// Looks up a tag field from the object, then parses its number.
// FUNCTION: 0x00420A90
int __stdcall FUN_00420A90(void* param_1) {
    FeslObject* obj = static_cast<FeslObject*>(param_1);
    int value = obj->FUN_0041FC40(DAT_00BF1494);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}
