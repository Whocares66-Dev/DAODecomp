class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual __int64 LTell(); virtual void unk18(); virtual __int64 LGetLength();
};
class GBufferedFile {
public:
    virtual __int64 LGetLength();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    unsigned unk1C;
};
// FUNCTION: 0x0041C020
__int64 GBufferedFile::LGetLength() {
    __int64 length = unk10->LGetLength();
    if (length != -1 && unk18 == 2) {
        __int64 buffered = unk10->LTell() + unk1C;
        if (buffered > length) length = buffered;
    }
    return length;
}

