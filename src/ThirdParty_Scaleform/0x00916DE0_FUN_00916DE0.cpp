struct GZLibFile {
    int pad0[4];
    void *unk10;
    int FUN_00916DE0();
};

// Forwards the second virtual operation through the wrapped object when present.
// FUNCTION: 0x00916DE0
int GZLibFile::FUN_00916DE0() {
    if (unk10) {
        void *object = *(void **)unk10;
        return (*(int (__thiscall ***)(void *))object)[1](object);
    }
    return 0;
}
