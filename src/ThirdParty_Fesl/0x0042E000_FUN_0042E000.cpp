// Sets a tag and named values on a Fesl object.
struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

// FUNCTION: 0x0042E000
void __stdcall FUN_0042E000(DaoObj* object, int lid, int gid, int pid, char keep)
{
    object->FUN_0041FE20();
    object->tag18 = 0x48584652;
    object->val28 = 3;
    object->FUN_00424580("LID", lid);
    object->FUN_00424580("GID", gid);
    object->FUN_00424580("PID", pid);
    object->FUN_00424580("HKEEP", keep != 0);
}