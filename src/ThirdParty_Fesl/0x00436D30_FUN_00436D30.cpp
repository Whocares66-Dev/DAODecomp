struct FeslStream {
    virtual void vf0();
    virtual void seek(__int64, int);
    virtual void write(const void*, int);
    int pad[257];
    unsigned unk408, unk40C, unk410;
    int unk414;
};
struct FeslWrapper {
    int unk0;
    FeslStream* unk4;
    void FUN_00436D30(const void*, int);
};
// Writes data at a displaced stream position and restores the saved offsets.
// FUNCTION: 0x00436D30
void FeslWrapper::FUN_00436D30(const void* data, int size) {
    unsigned a = unk4->unk408;
    unsigned b = unk4->unk410;
    if (size < 0) unk4->seek((unsigned)(size + 0x80000000u), 4);
    else unk4->seek((__int64)size + 0x80000000i64, 4);
    unk4->write(data, size);
    if (unk4->unk414) {
        if (b > unk4->unk40C) unk4->unk414 = -1002;
        else unk4->unk410 = b;
        if (a > unk4->unk40C) unk4->unk414 = -1002;
        else unk4->unk408 = a;
    }
}

