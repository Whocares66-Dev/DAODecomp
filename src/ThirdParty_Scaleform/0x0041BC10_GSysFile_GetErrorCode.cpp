class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
};
class GSysFile {
public:
    virtual int GetErrorCode();
    int pad04[3];
    GFile* unk10;
};
// FUNCTION: 0x0041BC10
int GSysFile::GetErrorCode() {
    GFile* file = unk10;
    if (file) return file->GetErrorCode();
    return 0x1001;
}

