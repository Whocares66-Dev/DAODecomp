namespace GUI {
class ScaleformResourceFile {
public:
    virtual ~ScaleformResourceFile();
    virtual void GetFilePath();
    virtual bool IsValid() const;
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
};
}

// FUNCTION: 0x00916B00
__int64 GUI::ScaleformResourceFile::LTell() {
    return Tell();
}
