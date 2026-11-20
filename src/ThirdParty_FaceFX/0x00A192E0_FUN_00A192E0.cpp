class FaceFXObject {
public:
    int unk0;
    int unk4;
    unsigned GetDword_0x10();
    void* FUN_00A0E2E0(void*);
};
class FxTicker {
public:
    FxTicker* FUN_00A0E350(int*);
    FxTicker* FUN_00A0E3C0(int*);
};
class FxArchiveField {
public:
    void FUN_00A18AD0(FxTicker*);
};
class FxTarget {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(FaceFXObject*);
    char pad4[0x2c];
    int unk30[4];
    int unk40;
    int unk44;
    int unk48;
    FxArchiveField unk4C;
};
FxTicker* FUN_00A1C510(FaceFXObject*, int*);
// Serializes the target's base and fields through a FaceFX object.
// FUNCTION: 0x00A192E0
void FUN_00A192E0(FaceFXObject* archive, FxTarget* target)
{
    if (archive->GetDword_0x10() < 0x6a4 && (archive->unk4 == 0 || archive->unk4 == 1)) {
        int version = 2;
        archive->FUN_00A0E2E0(&version);
    }
    target->v3(archive);
    target->unk4C.FUN_00A18AD0(FUN_00A1C510(archive, target->unk30)->FUN_00A0E350(&target->unk40)->FUN_00A0E3C0(&target->unk44));
}

