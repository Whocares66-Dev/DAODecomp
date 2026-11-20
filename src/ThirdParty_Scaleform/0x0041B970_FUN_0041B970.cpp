class GFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

class GDelegatedFile {
public:
    virtual void d0();
    int unk04;
    int unk08;
    int unk0C;
    GFile* pFile;
    void FUN_0041B970();
};

// Delegates the operation to the underlying file's virtual slot 6.
// FUNCTION: 0x0041B970
void GDelegatedFile::FUN_0041B970()
{
    pFile->v6();
}
