class GFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int v8();
};

class GDelegatedFile {
public:
    virtual void d0();
    int unk04;
    int unk08;
    int unk0C;
    GFile* pFile;
    int FUN_0041B980();
};

// FUNCTION: 0x0041B980
int GDelegatedFile::FUN_0041B980()
{
    return pFile->v8();
}
