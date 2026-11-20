struct GFxLoadQueueEntryMT_LoadMovie {
    int pad0[5];
    int unk14;
    bool vfunction3();
};

bool __fastcall FUN_0094F6E0(int self);

// FUNCTION: 0x0094F790
bool GFxLoadQueueEntryMT_LoadMovie::vfunction3() {
    return FUN_0094F6E0(unk14);
}
