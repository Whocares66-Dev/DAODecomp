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
};
}

// FUNCTION: 0x00523060
int GUI::ScaleformResourceFile::BytesAvailable() {
    int len = GetLength();
    int pos = Tell();
    return len - pos;
}
