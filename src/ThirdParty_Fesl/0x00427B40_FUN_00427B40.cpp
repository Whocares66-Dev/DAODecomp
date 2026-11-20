extern char* DAT_00BF19AC;
typedef struct { int pad[6]; int unk18; void FUN_0041FE20(); void FUN_00424690(const char*, const char*); } Obj;
// Sets the transaction marker and adds TXN and gameId fields.
// FUNCTION: 0x00427B40
void __stdcall FUN_00427B40(Obj* obj, const char* gameId) {
    char* value = DAT_00BF19AC;
    obj->FUN_0041FE20();
    obj->unk18 = 0x6773756d;
    obj->FUN_00424690("TXN", value);
    obj->FUN_00424690("gameId", gameId);
}

