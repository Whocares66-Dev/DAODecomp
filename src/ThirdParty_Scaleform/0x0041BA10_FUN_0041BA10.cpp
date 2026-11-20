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
    virtual void v14();
    virtual void v15();
    virtual void v16(int);
};
class GDelegatedFile {
public:
    char pad0[0x10];
    GFile* pFile;
    void FUN_0041BA10(int);
};
// Forwards virtual slot 0x40 to the delegated file.
// FUNCTION: 0x0041BA10
void GDelegatedFile::FUN_0041BA10(int x) {
    pFile->v16(x);
}
