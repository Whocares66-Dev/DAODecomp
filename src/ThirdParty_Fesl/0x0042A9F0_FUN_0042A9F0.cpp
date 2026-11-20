struct FeslObject {
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    int pad[6];
    int unk18;
};
extern const char* DAT_00BF1508;

// Initializes a transaction object and assigns its type and name fields.
// FUNCTION: 0x0042A9F0
void __stdcall FUN_0042A9F0(FeslObject* object, const char* name)
{
    const char* value = DAT_00BF1508;
    object->FUN_0041FE20();
    object->unk18 = 0x61636374;
    object->FUN_00424690("TXN", value);
    object->FUN_00424690("name", name);
}

