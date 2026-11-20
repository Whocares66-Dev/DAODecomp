// Stand-in: the owning class is unnamed in the packet; callee 0x0043A0D0 is a member taking no stack arguments.
struct FeslObj {
    char pad0[0x44];
    int unk44;
    void FUN_0043A0D0();
    bool FUN_0043AEB0();
};

// FUNCTION: 0x0043AEB0
bool FeslObj::FUN_0043AEB0() {
    FUN_0043A0D0();
    return 0 < unk44;
}
