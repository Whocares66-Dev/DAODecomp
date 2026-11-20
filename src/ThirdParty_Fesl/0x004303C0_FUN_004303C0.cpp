struct Param { int unk0; };
class Owner {
public:
    char pad0[0x10];
    int unk10;
    Param* FUN_00425020(int);
    Param* FUN_0042FC80();
    bool FUN_00424CE0(void*, Param*);
    void FUN_00425060(Param*);
    bool FUN_004303C0(void*, int);
};
// Finds or acquires an entry and processes it.
// FUNCTION: 0x004303C0
bool Owner::FUN_004303C0(void* arg, int key)
{
    Param* entry;
    if (key)
        entry = FUN_00425020(key);
    else if (unk10)
        entry = FUN_00425020(unk10);
    else {
        entry = FUN_0042FC80();
        if (entry) unk10 = entry->unk0;
    }
    if (entry) { if (FUN_00424CE0(arg, entry)) FUN_00425060(entry); return true; } return false;
}



