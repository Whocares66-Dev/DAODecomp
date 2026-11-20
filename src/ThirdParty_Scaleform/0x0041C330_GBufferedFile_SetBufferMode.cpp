class GFile {
public:
    virtual void vf00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual bool vf0C();
};
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20;
    enum BufferModeType { Mode0, Mode1, Mode2 };
    void FlushBuffer();
    bool SetBufferMode(BufferModeType mode);
};
// FUNCTION: 0x0041C330
bool GBufferedFile::SetBufferMode(BufferModeType mode) {
    if (!unk14) return false;
    if (mode != unk18) FlushBuffer();
    if (mode == Mode2 && (!unk10 || !unk10->vf0C())) return false;
    unk18 = mode;
    unk1C = 0;
    unk20 = 0;
    return true;
}
