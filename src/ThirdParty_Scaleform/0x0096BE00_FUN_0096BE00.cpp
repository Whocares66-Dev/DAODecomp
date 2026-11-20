class GFile {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void vfunction8();
};

class GDelegatedFile {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void vfunction8();
    int unk04;
    int unk08;
    int unk0C;
    GFile* pFile;
};

// FUNCTION: 0x0096BE00
void GDelegatedFile::vfunction8() {
    pFile->vfunction8();
}
