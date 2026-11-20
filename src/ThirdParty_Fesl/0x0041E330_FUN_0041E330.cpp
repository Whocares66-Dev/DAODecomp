struct FeslObject { virtual ~FeslObject(); };
struct FUN_0041E300 {
    char pad0[4];
    FeslObject* unk04;
    char pad08[0xd4];
    FeslObject* unkDC;
    FeslObject* unkE0;
    void Remove(int value);
    void FUN_0041E330();
};
// Removes the registered object and releases three owned objects.
// FUNCTION: 0x0041E330
void FUN_0041E300::FUN_0041E330() {
    if (unkDC) {
        Remove(unkE0 ? (int)unkE0 + 8 : 0);
        delete unkE0;
        unkE0 = 0;
        delete unkDC;
        unkDC = 0;
        delete unk04;
        unk04 = 0;
    }
}
