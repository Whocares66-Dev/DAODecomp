struct Object {
    int pad0[6];
    int type;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern const char DAT_00AE31D8[];
extern const char DAT_00AE39B8[];
extern char* DAT_00BF14C0;

// FUNCTION: 0x0042A710 FUN_0042A710
void __stdcall FUN_0042A710(Object* object, char* name) {
    char* value = DAT_00BF14C0;
    object->FUN_0041FE20();
    object->type = 0x61636374;
    object->FUN_00424690(DAT_00AE31D8, value);
    object->FUN_00424690(DAT_00AE39B8, name);
}
