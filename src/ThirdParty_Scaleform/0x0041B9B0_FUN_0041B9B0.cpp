class GFile {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual int Slot11(int x);
};

class GDelegatedFile {
public:
    char pad0[0x10];
    GFile* file;
    int FUN_0041B9B0(int x);
};

// Delegates the virtual operation to the wrapped file.
// FUNCTION: 0x0041B9B0
int GDelegatedFile::FUN_0041B9B0(int x)
{
    return file->Slot11(x);
}



