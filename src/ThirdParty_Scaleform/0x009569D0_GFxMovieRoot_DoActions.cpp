// Candidate for 0x009569D0 GFxMovieRoot::DoActions.

struct Item {
    void FUN_0094E5F0(void* arg);
};

struct Obj {
    int unk0, unk4, unk8, unkC;
    Obj(int value);
    void FUN_00956810();
    Item* FUN_00956830();
};

class GFxMovieRoot {
public:
    char pad0[0xa18];
    void DoActions();
};

// FUNCTION: 0x009569D0
void GFxMovieRoot::DoActions()
{
    Obj local((int)((char*)this + 0xa18));
    Item* item = local.FUN_00956830();
    while (item != 0) {
        item->FUN_0094E5F0(this);
        item = local.FUN_00956830();
    }
    local.FUN_00956810();
}
