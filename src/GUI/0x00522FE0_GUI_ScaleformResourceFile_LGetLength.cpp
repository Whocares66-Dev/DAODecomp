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
};
}

// FUNCTION: 0x00522FE0
__int64 GUI::ScaleformResourceFile::LGetLength() {
    return GetLength();
}
