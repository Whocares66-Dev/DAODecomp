struct FeslField {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Read(char *, int);
    int unk4, unk8;
};
struct FeslRecord { int unk0; FeslField unk4; FeslField unk10; };
struct FeslContext { void FUN_00424690(const char *, const char *); };
// Reads two fields and forwards their text to the context.
// FUNCTION: 0x0042BA50
void __stdcall FUN_0042BA50(FeslContext *context, FeslRecord *record, const char *a, const char *b) {
    int storage[7];
    char *buf = (char*)storage;
    buf[0] = 0;
    record->unk4.Read(buf, 25);
    context->FUN_00424690(a, buf);
    buf[0] = 0;
    record->unk10.Read(buf, 25);
    context->FUN_00424690(b, buf);
}

