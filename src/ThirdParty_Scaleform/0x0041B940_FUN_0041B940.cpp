class GFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

class GDelegatedFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int pad4[3];
    GFile* pFile;
    void vfunction4();
};

// FUNCTION: 0x0041B940
void GDelegatedFile::vfunction4()
{
    pFile->v3();
}
