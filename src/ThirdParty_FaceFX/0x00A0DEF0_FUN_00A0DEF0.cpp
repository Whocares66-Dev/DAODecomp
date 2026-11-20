struct FxStream {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10(void*, int);
    virtual void unk14(void*, int);
};
struct FxArchive {
    FxStream* unk0;
    int unk4;
    int unk8;
    bool unkC;
};
__forceinline bool saving(FxArchive* a) { return a->unk4 == 4 || a->unk4 == 2 || a->unk4 == 3; }
__forceinline void write(FxArchive* a, void* item) {
 if (a->unk8 == 1) a->unk0->unk14(item, 1);
 else a->unk0->unk14(item, 1);
}
// Processes a byte through the stream selected by the archive mode.
// FUNCTION: 0x00A0DEF0
FxArchive* __cdecl FUN_00A0DEF0(FxArchive* archive, void* item) {
 if (archive->unkC) {
  if (saving(archive)) write(archive, item);
  else archive->unk0->unk10(item, 1);
 }
 return archive;
}
