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
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
};

class GDelegatedFile {
public:
    virtual void v0();
    char pad[0xc];
    GFile* pFile;
    void FUN_0041B9D0();
};

// Forwards the operation in vtable slot 13 to the delegated file.
// FUNCTION: 0x0041B9D0
void GDelegatedFile::FUN_0041B9D0()
{
    pFile->v13();
}
