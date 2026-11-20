class GDelegatedFile {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    char pad04[12];
    GDelegatedFile* delegatedFile;
    void FUN_0041B960();
};

// Forwards an operation to the delegated file's virtual slot 0x14.
// FUNCTION: 0x0041B960
void GDelegatedFile::FUN_0041B960()
{
    delegatedFile->Slot14();
}
