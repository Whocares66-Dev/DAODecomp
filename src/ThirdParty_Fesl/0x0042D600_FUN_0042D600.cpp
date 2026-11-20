struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, const char* value);
};

// Sets a tag and adds the USER and TYPE values to the object.
// FUNCTION: 0x0042D600
void __stdcall FUN_0042D600(DaoObj* object, const char* user, int type)
{
    object->FUN_0041FE20();
    object->tag18 = 0x47444154;
    object->val28 = 3;
    object->FUN_00424690("USER", user);
    switch (type) {
    case 0: object->FUN_00424690("TYPE", "G"); break;
    case 1: object->FUN_00424690("TYPE", "P"); break;
    }
}
