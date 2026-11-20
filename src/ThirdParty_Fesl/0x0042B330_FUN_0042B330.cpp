struct FUN_0042B330_Object {
    void FUN_0041FE20();
    void FUN_00424690(const char*, int);
};
extern char* DAT_00BF15BC;
// FUNCTION: 0x0042B330
void __stdcall FUN_0042B330(FUN_0042B330_Object* obj) {
    char* value = DAT_00BF15BC;
    obj->FUN_0041FE20();
    *(int*)((char*)obj + 0x18) = 0x61636374;
    obj->FUN_00424690("TXN", (int)value);
}
