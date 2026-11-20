struct FUN_00982E40 {
    int pad0[6];
    int unk18;
    void Run(int, int, int);
};
void FUN_009333D0(int, const char*, int);
// FUNCTION: 0x00982E40
void FUN_00982E40::Run(int arg1, int arg2, int arg3) {
    FUN_009333D0(unk18, "Error: Null or invalid 'this' is used for a method of %s class.\n", arg1);
}
