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
    int pad0[11];
    int unk30;
    int unk34;
};
}

// FUNCTION: 0x00523030
int GUI::ScaleformResourceFile::SkipBytes(int count)
{
    int avail = BytesAvailable();
    int n = (count < avail) ? count : BytesAvailable();
    unk34 += n;
    return n;
}
