struct FaceFXObject {
    int unk0, unk4;
    void* FUN_00A0E2E0(void*);
    void FUN_00A0F1E0(FaceFXObject*);
};
struct FxTicker {
    int pad0[3];
    int unkC;
    FaceFXObject unk10;
    FxTicker* FUN_00A0ECA0(FaceFXObject*);
    FxTicker* FUN_00A0E350(int);
    void FUN_00A0E770();
};
// Updates an object from an archive and processes its associated data.
// FUNCTION: 0x00A0F650
FaceFXObject* FUN_00A0F650(FaceFXObject* archive, FxTicker* object) {
    unsigned int version = 1;
    archive->FUN_00A0E2E0(&version);
    if ((unsigned short)version >= 1)
        object->unk10.FUN_00A0F1E0(archive);
    object->FUN_00A0ECA0(archive)->FUN_00A0E350((int)&object->unkC);
    if (archive->unk4 == 0 || archive->unk4 == 1)
        object->FUN_00A0E770();
    return archive;
}
