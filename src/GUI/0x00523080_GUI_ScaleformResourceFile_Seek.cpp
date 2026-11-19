namespace GUI {
class ScaleformResourceFile {
public:
    virtual ~ScaleformResourceFile();
    virtual void GetFilePath();
    virtual bool IsValid() const;
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char* buf, int count);
    virtual int Read(unsigned char* buf, int count);
    virtual int SkipBytes(int count);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int offset, int whence);
    int pad0[11];
    int unk30;
    int unk34;
};
}

// FUNCTION: 0x00523080
int GUI::ScaleformResourceFile::Seek(int offset, int whence) {
    int base = 0;
    switch (whence) {
    case 0:
        base = 0;
        break;
    case 1:
        base = Tell();
        break;
    case 2:
        base = GetLength();
        break;
    }
    int pos = base + offset;
    int len = GetLength();
    int result = (pos < len) ? pos : GetLength();
    unk34 = unk30 + result;
    return Tell();
}
