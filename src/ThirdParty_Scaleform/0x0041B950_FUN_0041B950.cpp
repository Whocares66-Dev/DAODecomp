class GFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class GDelegatedFile {
public:
    virtual void d0();
    int unk04, unk08, unk0C;
    GFile* pFile;
    void FUN_0041B950();
};

// Delegates the operation in slot 4 to the underlying file.
// FUNCTION: 0x0041B950
void GDelegatedFile::FUN_0041B950()
{
    pFile->v4();
}
