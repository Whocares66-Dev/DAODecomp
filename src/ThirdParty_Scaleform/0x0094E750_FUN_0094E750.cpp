struct Item {
    int pad0[13];
    int unk34;
    void FUN_00422C80();
};
struct Owner {
    int pad0[0xAA4 / 4];
    Item** unkAA4;
    unsigned unkAA8;
    void FUN_0094E750(int id);
};
// Finds an array entry with a matching identifier and invokes its handler.
// FUNCTION: 0x0094E750
void Owner::FUN_0094E750(int id) {
    for (unsigned i = 0; i < unkAA8; ++i) {
        if (unkAA4[i] && unkAA4[i]->unk34 == id) {
            unkAA4[i]->FUN_00422C80();
            return;
        }
    }
}
