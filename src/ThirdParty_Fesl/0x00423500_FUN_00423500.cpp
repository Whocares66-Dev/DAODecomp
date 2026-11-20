struct FeslListener {
    virtual void unk00();
    virtual void unk04(int, int, int);
};
struct FeslEntry { FeslListener* listener; int unk04; };
struct FeslState {
    int unk00;
    int unk04;
    FeslEntry entries[8];
    void FUN_00423500(int value, int arg);
};
// Updates the value and notifies registered listeners when it changes.
// FUNCTION: 0x00423500
void FeslState::FUN_00423500(int value, int arg) {
    if (value != unk04) {
        unk04 = value;
        for (FeslEntry* p = entries; p < entries + 8; ++p) {
            if (p->listener) p->listener->unk04(value, p->unk04, arg);
        }
    }
}
