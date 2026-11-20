class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual __int64 LTell();
};
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual __int64 LTell();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    unsigned unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
#pragma pack(pop)
// FUNCTION: 0x0041BF80
__int64 GBufferedFile::LTell() {
    if (unk18 == 1)
        return unk28 + ((unsigned __int64)unk1C - unk20);
    __int64 pos = unk10->LTell();
    if (pos != -1) {
        switch (unk18) {
        case 1: pos -= (unsigned)(unk20 - unk1C); break;
        case 2: pos += unk1C; break;
        }
    }
    return pos;
}
