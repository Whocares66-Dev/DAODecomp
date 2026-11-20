struct Context {
    char pad0[0x8c];
    unsigned short flags;
    char pad8e[0x12a];
    void* unk1B8;
    int FUN_00965460();
    void FUN_009665D0(void*);
    void FUN_00965490(void* value);
};

// FUNCTION: 0x00965490
void Context::FUN_00965490(void* value)
{
    if (FUN_00965460()) {
        FUN_009665D0(0);
    }
    unk1B8 = value;
    if (value) {
        flags |= 0x8000;
    } else {
        flags &= 0x7fff;
    }
}


