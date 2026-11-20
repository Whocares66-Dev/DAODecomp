namespace DirtySDK { void __cdecl TelemApiControl(void*, int, int, int); }

struct Wrapper {
    int pad0[3];
    void* unk0C;
    int pad10[2];
    int unk18;
    void FUN_0041E530(char param);
};

// FUNCTION: 0x0041E530
void Wrapper::FUN_0041E530(char param) {
    if (unk18 == 2)
        DirtySDK::TelemApiControl(unk0C, 0x68616c74, param == 0, 0);
}
