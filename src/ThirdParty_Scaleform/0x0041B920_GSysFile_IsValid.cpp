class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
};
class GSysFile {
public:
    virtual int IsValid();
    int pad04[3];
    GFile* unk10;
};
// FUNCTION: 0x0041B920
int GSysFile::IsValid() {
    GFile* file = unk10;
    if (file && file->IsValid()) return true;
    return false;
}
