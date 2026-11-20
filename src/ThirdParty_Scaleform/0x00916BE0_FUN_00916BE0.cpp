struct FileState;
struct RefOps {
    void (__thiscall *addRef)(FileState*);
    void (__fastcall *release)(FileState*, int);
};
struct FileState {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual int vf10();
    int unk04;
    RefOps* unk08;
};
extern "C" int __cdecl inflateInit_(void*, const char*, int);
struct StreamState {
    FileState* file;
    int stream[14];
    int unk3c, unk40;
    char unk44;
    int unk48, unk4c, unk50, unk54;
    StreamState* FUN_00916BE0(FileState*);
};
// Initializes the decompression stream for the supplied file.
// FUNCTION: 0x00916BE0
StreamState* StreamState::FUN_00916BE0(FileState* f) {
    file = 0;
    if (f) {
        f->unk08->addRef(f);
        if (file) file->unk08->release(file, 0);
    }
    file = f;
    unk3c = f->vf10();
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    stream[8] = 0;
    stream[9] = 0;
    stream[10] = 0;
    stream[0] = 0;
    stream[1] = 0;
    stream[3] = 0;
    stream[4] = 0;
    if (inflateInit_(stream, "1.2.3", 0x38)) {
        unk48 = 1;
        return this;
    }
    unk54 = 0;
    unk50 = 0;
    unk4c = 0;
    return this;
}

