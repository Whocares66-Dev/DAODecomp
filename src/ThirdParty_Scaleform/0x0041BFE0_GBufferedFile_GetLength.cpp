class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual int Tell(); virtual void unk14(); virtual int GetLength();
};
class GBufferedFile {
public:
    virtual int GetLength();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C;
};
// FUNCTION: 0x0041BFE0
int GBufferedFile::GetLength() {
    int length = unk10->GetLength();
    if (length != -1 && unk18 == 2) {
        int end = unk10->Tell() + unk1C;
        if (end <= length) end = length;
        return end;
    }
    return length;
}
