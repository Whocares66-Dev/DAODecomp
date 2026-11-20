class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual int Tell();
};
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual int Tell();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
#pragma pack(pop)
// FUNCTION: 0x0041BF40
int GBufferedFile::Tell() {
    if (unk18 == 1)
        return (int)unk28 - unk20 + unk1C;
    int pos = unk10->Tell();
    if (pos != -1) {
        switch (unk18) {
        case 1: pos += unk1C - unk20; break;
        case 2: pos += unk1C; break;
        }
    }
    return pos;
}
